#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define DEVICE "/dev/char_device"

struct data {
	int length;
	char *data;
};

#define POP_DATA _IOR('a', 'c', struct data *)

int main()
{
	int fd = open(DEVICE, O_RDWR);
	struct data d;
	d.length = 5;
	d.data = malloc(5);
	ioctl(fd, POP_DATA, &d);
	printf("Received: %.*s\n", d.length, d.data);
	close(fd);
	free(d.data);
	return 0;
}
