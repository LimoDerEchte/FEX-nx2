// SPDX-License-Identifier: MIT
#define _POSIX_C_SOURCE 200809L
#include "OunceWaylandLoop.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/poll.h>
#include <time.h>
#include <unistd.h>

enum SourceKind { Descriptor, GuestDescriptor, Transport, Timer, Idle };

#ifdef FEX_OUNCE_XWM
int fex_wayland_dup_guest_fd(int fd);
int fex_wayland_guest_fd_events(int fd, unsigned mask);
#endif

struct wl_event_source {
  struct wl_event_loop *loop;
  struct wl_list link;
  enum SourceKind kind;
  uint32_t mask;
  uint64_t sequence;
  bool removed;
  bool check;
  int fd;
  int poll_fd;
  uint64_t deadline;
  void *data;
  fex_wayland_ready_func_t ready;
  union {
    wl_event_loop_fd_func_t fd;
    wl_event_loop_timer_func_t timer;
    wl_event_loop_idle_func_t idle;
  } dispatch;
};

struct wl_event_loop {
  struct wl_list sources;
  struct wl_list retired;
  struct wl_signal destroyed;
  uint64_t sequence;
  bool dispatching;
};

static uint64_t now_ms(void) {
  struct timespec now = {0};
  clock_gettime(CLOCK_MONOTONIC, &now);
  return (uint64_t)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

static struct wl_event_source *add_source(struct wl_event_loop *loop, enum SourceKind kind, void *data) {
  struct wl_event_source *source = calloc(1, sizeof(*source));
  if (!source) return NULL;
  source->loop = loop;
  source->kind = kind;
  source->fd = -1;
  source->poll_fd = -1;
  source->data = data;
  source->sequence = ++loop->sequence;
  wl_list_insert(loop->sources.prev, &source->link);
  return source;
}

struct wl_event_loop *wl_event_loop_create(void) {
  struct wl_event_loop *loop = calloc(1, sizeof(*loop));
  if (!loop) return NULL;
  wl_list_init(&loop->sources);
  wl_list_init(&loop->retired);
  wl_signal_init(&loop->destroyed);
  return loop;
}

static void free_retired(struct wl_event_loop *loop) {
  while (!wl_list_empty(&loop->retired)) {
    struct wl_event_source *source = wl_container_of(loop->retired.next, source, link);
    wl_list_remove(&source->link);
    free(source);
  }
}

void wl_event_loop_destroy(struct wl_event_loop *loop) {
  wl_signal_emit_mutable(&loop->destroyed, loop);
  while (!wl_list_empty(&loop->destroyed.listener_list)) {
    struct wl_list *link = loop->destroyed.listener_list.next;
    wl_list_remove(link);
    wl_list_init(link);
  }
  while (!wl_list_empty(&loop->sources)) {
    struct wl_event_source *source = wl_container_of(loop->sources.next, source, link);
    wl_event_source_remove(source);
  }
  free_retired(loop);
  free(loop);
}

struct wl_event_source *wl_event_loop_add_fd(struct wl_event_loop *loop, int fd, uint32_t mask,
                                             wl_event_loop_fd_func_t dispatch, void *data) {
  bool guest = false;
  int owned = -1;
#ifdef FEX_OUNCE_XWM
  guest = fex_wayland_guest_fd_events(fd, mask) >= 0;
  if (guest) owned = fex_wayland_dup_guest_fd(fd);
#endif
  if (!guest) {
#ifdef F_DUPFD_CLOEXEC
  owned = fcntl(fd, F_DUPFD_CLOEXEC, 0);
#else
  owned = dup(fd);
  if (owned >= 0 && fcntl(owned, F_SETFD, FD_CLOEXEC) < 0) {
    const int error = errno;
    close(owned);
    errno = error;
    return NULL;
  }
#endif
  }
  if (owned < 0) return NULL;
  struct wl_event_source *source = add_source(loop, guest ? GuestDescriptor : Descriptor, data);
  if (!source) {
    close(owned);
    return NULL;
  }
  source->fd = fd;
  source->poll_fd = owned;
  source->mask = mask;
  source->dispatch.fd = dispatch;
  return source;
}

struct wl_event_source *fex_wayland_add_transport(struct wl_event_loop *loop, uint32_t mask,
                                                   fex_wayland_ready_func_t ready,
                                                   wl_event_loop_fd_func_t dispatch, void *data) {
  struct wl_event_source *source = add_source(loop, Transport, data);
  if (!source) return NULL;
  source->ready = ready;
  source->mask = mask;
  source->dispatch.fd = dispatch;
  return source;
}

int wl_event_source_fd_update(struct wl_event_source *source, uint32_t mask) {
  if (source->removed || (source->kind != Descriptor && source->kind != GuestDescriptor && source->kind != Transport)) {
    errno = EINVAL;
    return -1;
  }
  source->mask = mask;
  return 0;
}

struct wl_event_source *wl_event_loop_add_timer(struct wl_event_loop *loop,
                                                wl_event_loop_timer_func_t dispatch, void *data) {
  struct wl_event_source *source = add_source(loop, Timer, data);
  if (source) source->dispatch.timer = dispatch;
  return source;
}

int wl_event_source_timer_update(struct wl_event_source *source, int delay) {
  if (source->removed || source->kind != Timer || delay < 0) {
    errno = EINVAL;
    return -1;
  }
  source->deadline = delay ? now_ms() + delay : 0;
  return 0;
}

struct wl_event_source *wl_event_loop_add_signal(struct wl_event_loop *loop, int signal,
                                                 wl_event_loop_signal_func_t dispatch, void *data) {
  (void)loop;
  (void)signal;
  (void)dispatch;
  (void)data;
  errno = ENOTSUP;
  return NULL;
}

struct wl_event_source *wl_event_loop_add_idle(struct wl_event_loop *loop,
                                               wl_event_loop_idle_func_t dispatch, void *data) {
  struct wl_event_source *source = add_source(loop, Idle, data);
  if (source) source->dispatch.idle = dispatch;
  return source;
}

void wl_event_source_check(struct wl_event_source *source) {
  source->check = true;
}

int wl_event_source_remove(struct wl_event_source *source) {
  if (source->removed) return 0;
  source->removed = true;
  if (source->poll_fd >= 0) close(source->poll_fd);
  wl_list_remove(&source->link);
  wl_list_insert(&source->loop->retired, &source->link);
  return 0;
}

void wl_event_loop_dispatch_idle(struct wl_event_loop *loop) {
  for (;;) {
    struct wl_event_source *idle = NULL;
    struct wl_event_source *source;
    wl_list_for_each(source, &loop->sources, link) {
      if (source->kind == Idle) { idle = source; break; }
    }
    if (!idle) break;
    wl_event_source_remove(idle);
    idle->dispatch.idle(idle->data);
  }
}

static uint32_t event_mask(short flags) {
  uint32_t mask = 0;
  if (flags & POLLIN) mask |= WL_EVENT_READABLE;
  if (flags & POLLOUT) mask |= WL_EVENT_WRITABLE;
  if (flags & POLLHUP) mask |= WL_EVENT_HANGUP;
  if (flags & (POLLERR | POLLNVAL)) mask |= WL_EVENT_ERROR;
  return mask;
}

static int dispatch_ready(struct wl_event_loop *loop, int timeout) {
  const int capacity = wl_list_length(&loop->sources);
  struct pollfd *fds = capacity ? calloc(capacity, sizeof(*fds)) : NULL;
  struct wl_event_source **sources = capacity ? calloc(capacity, sizeof(*sources)) : NULL;
  if (capacity && (!fds || !sources)) {
    free(fds);
    free(sources);
    return -1;
  }
  const uint64_t now = now_ms();
  int count = 0;
  struct wl_event_source *source;
  wl_list_for_each(source, &loop->sources, link) {
    if (source->kind == Transport || source->kind == GuestDescriptor) {
      timeout = 0;
    } else if (source->kind == Timer && source->deadline) {
      const uint64_t delay = source->deadline <= now ? 0 : source->deadline - now;
      if (delay <= INT_MAX && (timeout < 0 || delay < (uint64_t)timeout)) timeout = delay;
    } else if (source->kind == Descriptor) {
      short events = 0;
      if (source->mask & WL_EVENT_READABLE) events |= POLLIN;
      if (source->mask & WL_EVENT_WRITABLE) events |= POLLOUT;
      fds[count] = (struct pollfd){.fd = source->poll_fd, .events = events};
      sources[count++] = source;
    }
  }
  int ready = 0;
  if (count) {
    ready = poll(fds, count, timeout);
  } else if (timeout > 0) {
    const struct timespec sleep = {timeout / 1000, (timeout % 1000) * 1000000L};
    nanosleep(&sleep, NULL);
  }
  if (ready < 0) {
    free(fds);
    free(sources);
    return -1;
  }
  for (int i = 0; i < count; ++i) {
    source = sources[i];
    if (!source->removed && fds[i].revents) source->dispatch.fd(source->fd, event_mask(fds[i].revents), source->data);
  }
  free(fds);
  free(sources);
  return 0;
}

static void dispatch_transport_and_timers(struct wl_event_loop *loop) {
  const uint64_t sequence = loop->sequence;
  const uint64_t now = now_ms();
  for (struct wl_list *link = loop->sources.next; link != &loop->sources;) {
    struct wl_event_source *source = wl_container_of(link, source, link);
    if (source->sequence > sequence) break;
    if (source->kind == Transport) {
      const uint32_t mask = source->ready(source->mask, source->data);
      if (mask) source->dispatch.fd(-1, mask, source->data);
#ifdef FEX_OUNCE_XWM
    } else if (source->kind == GuestDescriptor) {
      const int mask = fex_wayland_guest_fd_events(source->poll_fd, source->mask);
      if (mask > 0) source->dispatch.fd(source->fd, mask, source->data);
#endif
    } else if (source->kind == Timer && source->deadline && source->deadline <= now) {
      source->deadline = 0;
      source->dispatch.timer(source->data);
    }
    // A callback may remove either this source or its successor.
    if (source->removed) {
      link = loop->sources.next;
      while (link != &loop->sources) {
        struct wl_event_source *next = wl_container_of(link, next, link);
        if (next->sequence > source->sequence) break;
        link = link->next;
      }
    } else {
      link = source->link.next;
    }
  }
}

int wl_event_loop_dispatch(struct wl_event_loop *loop, int timeout) {
  if (loop->dispatching) { errno = EBUSY; return -1; }
  loop->dispatching = true;
  wl_event_loop_dispatch_idle(loop);
  const int status = dispatch_ready(loop, timeout);
  if (status == 0) {
    dispatch_transport_and_timers(loop);
    wl_event_loop_dispatch_idle(loop);
    bool again;
    do {
      again = false;
      const uint64_t sequence = loop->sequence;
      uint64_t previous = 0;
      for (;;) {
        struct wl_event_source *source = NULL;
        struct wl_event_source *candidate;
        wl_list_for_each(candidate, &loop->sources, link) {
          if (candidate->sequence > previous) { source = candidate; break; }
        }
        if (!source || source->sequence > sequence) break;
        previous = source->sequence;
        if (source->check && (source->kind == Descriptor || source->kind == Transport)) {
          again |= source->dispatch.fd(source->fd, 0, source->data) > 0;
        }
      }
    } while (again);
  }
  free_retired(loop);
  loop->dispatching = false;
  return status;
}

int wl_event_loop_get_fd(struct wl_event_loop *loop) {
  (void)loop;
  errno = ENOTSUP;
  return -1;
}

void wl_event_loop_add_destroy_listener(struct wl_event_loop *loop, struct wl_listener *listener) {
  wl_signal_add(&loop->destroyed, listener);
}

struct wl_listener *wl_event_loop_get_destroy_listener(struct wl_event_loop *loop, wl_notify_func_t notify) {
  return wl_signal_get(&loop->destroyed, notify);
}
