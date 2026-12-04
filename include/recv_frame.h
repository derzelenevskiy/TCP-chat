#pragma once
#include <cstddef>

int recv_frame(int sock_fd, char* buf, std::size_t buf_size);