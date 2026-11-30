// SPDX-License-Identifier: MIT
#pragma once

#include "GuestSocket.h"
#include "WaylandTransport.h"

#include <cerrno>
#include <cstring>

namespace Switch2Guest {
// Adapts the same stream objects used by Linux socket syscalls to the
// libwayland server. Descriptor conversion is supplied by the session.
template<typename File>
class WaylandStream {
public:
  using Socket = StreamSocket<File>;
  using ImportFile = int (*)(void*, const std::shared_ptr<File>&);
  using ExportFile = std::shared_ptr<File> (*)(void*, int);

  WaylandStream(std::shared_ptr<Socket> Endpoint, pid_t PID, uid_t UID, gid_t GID,
                void* FileContext, ImportFile Import, ExportFile Export, uint64_t* Epoch = nullptr)
    : Endpoint {std::move(Endpoint)}
    , FileContext {FileContext}
    , Import {Import}
    , Export {Export}
    , Epoch {Epoch}
    , Interface {
      this,
      [](uint32_t Mask, void* Data) { return static_cast<WaylandStream*>(Data)->Ready(Mask); },
      [](const msghdr* Message, int, void* Data) { return static_cast<WaylandStream*>(Data)->Send(*Message); },
      [](msghdr* Message, int, void* Data) { return static_cast<WaylandStream*>(Data)->Receive(*Message); },
      [](void* Data) {
        auto* Stream = static_cast<WaylandStream*>(Data);
        Stream->Endpoint.reset();
        Stream->Notify();
      },
      PID, UID, GID,
    } {}

  WaylandStream(const WaylandStream&) = delete;
  WaylandStream& operator=(const WaylandStream&) = delete;

  const FexWaylandTransport* Transport() const { return &Interface; }
  bool Connected() const { return Endpoint != nullptr; }

private:
  void Notify() const {
    if (Epoch) ++*Epoch;
  }
  uint32_t Ready(uint32_t Mask) const {
    uint32_t ReadyMask {};
    if (Endpoint->Input.empty() && Endpoint->EndOfStream()) return WL_EVENT_HANGUP;
    if ((Mask & WL_EVENT_READABLE) && !Endpoint->Input.empty()) ReadyMask |= WL_EVENT_READABLE;
    if ((Mask & WL_EVENT_WRITABLE) && Endpoint->WriteSpace()) ReadyMask |= WL_EVENT_WRITABLE;
    return ReadyMask;
  }

  static ssize_t Fail(int Error) {
    errno = Error;
    return -1;
  }

  ssize_t Send(const msghdr& Message) {
    const auto Peer = Endpoint->Peer.lock();
    if (!Peer || Peer->ShutRead || Endpoint->ShutWrite) return Fail(EPIPE);
    size_t Remaining = Endpoint->WriteSpace();
    if (!Remaining) return Fail(EAGAIN);

    std::vector<std::shared_ptr<File>> Files;
    auto MutableMessage = Message;
    for (auto* Header = CMSG_FIRSTHDR(&MutableMessage); Header; Header = CMSG_NXTHDR(&MutableMessage, Header)) {
      if (Header->cmsg_level != SOL_SOCKET || Header->cmsg_type != SCM_RIGHTS ||
          Header->cmsg_len < CMSG_LEN(0) || !Export) return Fail(ENOTSUP);
      const auto Count = (Header->cmsg_len - CMSG_LEN(0)) / sizeof(int);
      for (size_t Index = 0; Index < Count; ++Index) {
        int FD;
        std::memcpy(&FD, CMSG_DATA(Header) + Index * sizeof(FD), sizeof(FD));
        auto Reference = Export(FileContext, FD);
        if (!Reference) return Fail(EBADF);
        Files.push_back(std::move(Reference));
      }
    }
    size_t Sent {};
    for (size_t Index = 0; Index < static_cast<size_t>(Message.msg_iovlen) && Remaining; ++Index) {
      const auto& Vector = Message.msg_iov[Index];
      const auto Length = std::min(Remaining, Vector.iov_len);
      if (!Length) continue;
      Sent += Endpoint->Send({static_cast<const uint8_t*>(Vector.iov_base), Length}, std::move(Files));
      Remaining -= Length;
    }
    if (Sent) Notify();
    return Sent;
  }

  ssize_t Receive(msghdr& Message) {
    if (Endpoint->Input.empty()) return Endpoint->EndOfStream() ? 0 : Fail(EAGAIN);
    size_t Limit {};
    for (size_t Index = 0; Index < static_cast<size_t>(Message.msg_iovlen); ++Index) {
      Limit += std::min(Socket::Capacity - Limit, Message.msg_iov[Index].iov_len);
    }
    const auto Bytes = Endpoint->MessageBytes(Limit);
    const auto* Rights = Endpoint->MessageRights(Bytes);
    Message.msg_flags = 0;
    Message.msg_namelen = 0;
    if (Rights) {
      const auto Capacity = Message.msg_controllen >= CMSG_LEN(0) ?
        (Message.msg_controllen - CMSG_LEN(0)) / sizeof(int) : 0;
      size_t Count {};
      for (const auto& Reference : Rights->Files) {
        if (Count >= Capacity || !Import) {
          Message.msg_flags |= MSG_CTRUNC;
          break;
        }
        const int FD = Import(FileContext, Reference);
        if (FD < 0) {
          Message.msg_flags |= MSG_CTRUNC;
          break;
        }
        auto* Header = CMSG_FIRSTHDR(&Message);
        std::memcpy(CMSG_DATA(Header) + Count * sizeof(FD), &FD, sizeof(FD));
        ++Count;
      }
      if (Count) {
        auto* Header = CMSG_FIRSTHDR(&Message);
        Header->cmsg_level = SOL_SOCKET;
        Header->cmsg_type = SCM_RIGHTS;
        Header->cmsg_len = CMSG_LEN(Count * sizeof(int));
        Message.msg_controllen = std::min<size_t>(Message.msg_controllen, CMSG_SPACE(Count * sizeof(int)));
      } else {
        Message.msg_controllen = 0;
      }
    } else {
      Message.msg_controllen = 0;
    }

    auto Input = Endpoint->Input.begin();
    auto Remaining = Bytes;
    for (size_t Index = 0; Index < static_cast<size_t>(Message.msg_iovlen) && Remaining; ++Index) {
      const auto Length = std::min(Remaining, Message.msg_iov[Index].iov_len);
      std::copy_n(Input, Length, static_cast<uint8_t*>(Message.msg_iov[Index].iov_base));
      Input += Length;
      Remaining -= Length;
    }
    Endpoint->Consume(Bytes);
    if (Bytes) Notify();
    return Bytes;
  }

  std::shared_ptr<Socket> Endpoint;
  void* FileContext;
  ImportFile Import;
  ExportFile Export;
  uint64_t* Epoch;
  const FexWaylandTransport Interface;
};
} // namespace Switch2Guest
