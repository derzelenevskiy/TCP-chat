#pragma once
#include <sys/socket.h>

int send_all(int sock_fd, const void *buf, size_t len);