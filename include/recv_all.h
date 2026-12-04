#pragma once
#include <sys/socket.h>

int recv_all(int sock_fd, void *buf, size_t len);