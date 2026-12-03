#pragma once
#include <sys/socket.h>

#ifndef TCP_CHAT_SEND_ALL_H
#define TCP_CHAT_SEND_ALL_H

static int send_all(int sock_fd, const void *buf, size_t len);

#endif //TCP_CHAT_SEND_ALL_H
