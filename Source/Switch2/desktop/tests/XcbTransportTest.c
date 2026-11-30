// SPDX-License-Identifier: MIT
#include "XcbTransport.h"

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <xcb/xcb.h>

struct Server {
  uint8_t request[64], reply[64];
  size_t sent, pending;
  unsigned step;
  bool closed;
};

static uint32_t ready(uint32_t mask, void* data) {
  struct Server* server = data;
  return mask & (WL_EVENT_WRITABLE | (server->pending ? WL_EVENT_READABLE : 0));
}

static ssize_t send_request(const struct msghdr* message, int flags, void* data) {
  (void)flags;
  struct Server* server = data;
  size_t size = 0;
  for (size_t i = 0; i < message->msg_iovlen; ++i) {
    const struct iovec* part = &message->msg_iov[i];
    if (!part->iov_len) continue;
    assert(part->iov_len <= sizeof(server->request) - server->sent);
    memcpy(server->request + server->sent, part->iov_base, part->iov_len);
    server->sent += part->iov_len;
    size += part->iov_len;
  }
  return size;
}

static ssize_t receive_reply(struct msghdr* message, int flags, void* data) {
  (void)flags;
  struct Server* server = data;
  if (!server->pending) {
    errno = EAGAIN;
    return -1;
  }
  assert(message->msg_iovlen == 1);
  size_t size = message->msg_iov[0].iov_len;
  if (size > server->pending) size = server->pending;
  memcpy(message->msg_iov[0].iov_base, server->reply, size);
  server->pending -= size;
  memmove(server->reply, server->reply + size, server->pending);
  return size;
}

static void disconnect(void* data) {
  ((struct Server*)data)->closed = true;
}

static bool run_server(void* data) {
  struct Server* server = data;
  if (server->step++ == 0) {
    assert(server->sent == sizeof(xcb_setup_request_t) && server->request[0] == 'l');
    const xcb_setup_t setup = {
      .status = 1, .protocol_major_version = 11, .length = (sizeof(xcb_setup_t) - 8) / 4,
      .resource_id_base = 0x200000, .resource_id_mask = 0x1fffff, .maximum_request_length = 4096,
    };
    memcpy(server->reply, &setup, sizeof(setup));
    server->pending = sizeof(setup);
  } else {
    assert(server->sent == sizeof(xcb_get_input_focus_request_t) && server->request[0] == XCB_GET_INPUT_FOCUS);
    // The X11 reply header occupies 32 wire bytes, including padding.
    const xcb_get_input_focus_reply_t reply = {.response_type = 1, .sequence = 1, .focus = 42};
    memset(server->reply, 0, 32);
    memcpy(server->reply, &reply, sizeof(reply));
    server->pending = 32;
  }
  server->sent = 0;
  return true;
}

int main(void) {
  struct Server server = {0};
  const struct FexWaylandTransport transport = {
    .data = &server, .ready = ready, .send = send_request,
    .receive = receive_reply, .disconnect = disconnect,
  };
  const int fd = fex_xcb_open_transport(&transport, run_server, &server);
  assert(fd >= 0);
  assert(fex_xcb_open_transport(&transport, run_server, &server) < 0 && errno == EBUSY);
  xcb_connection_t* connection = xcb_connect_to_fd(fd, NULL);
  assert(!xcb_connection_has_error(connection));
  assert(xcb_get_setup(connection)->protocol_major_version == 11);
  xcb_get_input_focus_reply_t* reply = xcb_get_input_focus_reply(connection, xcb_get_input_focus(connection), NULL);
  assert(reply && reply->focus == 42);
  free(reply);
  xcb_disconnect(connection);
  assert(server.step == 2 && server.closed);
  assert(fex_xcb_transport_ready(WL_EVENT_READABLE) == WL_EVENT_HANGUP);
  puts("XCB setup, synchronous request, guest progress and disconnect passed.");
}
