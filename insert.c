#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define DEVICE "/dev/char_device"

struct data {
	int length;
	char *data;
};

#define PUSH_DATA _IOW('a', 'b', struct data *)

int main()
{
	int fd = open(DEVICE, O_RDWR);

	struct data d;
	d.length = 5;
	d.data = malloc(5);

	memcpy(d.data, "hello", 5);

	ioctl(fd, PUSH_DATA, &d);

	close(fd);
	free(d.data);
	return 0;
}
