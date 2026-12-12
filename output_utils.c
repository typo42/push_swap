#include "push_swap.h"

void ps_putsize_fd(size_t n, int fd)
{
	if (n >= 10)
		ps_putsize_fd(n / 10, fd);
	ft_putchar_fd(n % 10 + '0', fd);
}