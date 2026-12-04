#pragma once
#include <cstddef>

int send_frame(int sock_fd, const void* buf, std::size_t len);
