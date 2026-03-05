#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define DEVICE "/dev/char_device"
#define SET_SIZE_OF_QUEUE _IOW('a', 'a', int *)

int main()
{
	int fd = open(DEVICE, O_RDWR);
	int size = 10;
	ioctl(fd, SET_SIZE_OF_QUEUE, &size);
	close(fd);
	return 0;
}
