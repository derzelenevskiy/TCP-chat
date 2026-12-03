#pragma once
#include <sys/socket.h>

#ifndef TCP_CHAT_RECV_ALL_H
#define TCP_CHAT_RECV_ALL_H

static int recv_all(int sock_fd, char *buf, size_t len);

#endif //TCP_CHAT_RECV_ALL_H
