#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/ioctl.h>
#include <linux/slab.h>
#include <linux/wait.h>

static char *queue_buffer = NULL;
static int queue_size = 0;
static int front = 0;
static int rear = 0;
static int count = 0;
static wait_queue_head_t char_device_wait_queue;

#define SET_SIZE_OF_QUEUE _IOW('a', 'a', int *)
struct data {
	int length;
	char *data;
};
#define PUSH_DATA _IOW('a', 'b', struct data *)
#define POP_DATA  _IOR('a', 'c', struct data *)

#define DEVICE_NAME "char_device"

static int major;
static struct class *char_device_class;
static struct cdev char_device_cdev;

static int char_device_open(struct inode *inode, struct file *file)
{
	printk("this device will open\n");
	return 0;
}

static int char_device_release(struct inode *inode, struct file *file)
{
	printk("this device will close\n");
	return 0;
}

static long my_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int size;
	struct data user_data;
	int i;

	switch (cmd)
	{
		case SET_SIZE_OF_QUEUE:
			if (copy_from_user(&size, (int __user *)arg, sizeof(int)))
				return -EFAULT;
			if (queue_buffer)
				kfree(queue_buffer);
			queue_buffer = kmalloc(size, GFP_KERNEL);
			if (!queue_buffer)
				return -ENOMEM;
			queue_size = size;
			front = 0;
			rear = 0;
			count = 0;

			printk("QUEUE created with size: %d\n", size);
			break;
		case PUSH_DATA:
			if (copy_from_user(&user_data,(struct data __user *)arg,sizeof(struct data)))
				return -EFAULT;
			for (i = 0; i< user_data.length; i++)
			{
				if (count == queue_size)
			{
					printk("Queue filled\n");
					break;
				}
				char temp;
				copy_from_user(&temp,user_data.data + i,1);
				queue_buffer[rear] = temp;
				rear = (rear + 1) % queue_size;
				count++;
			}
			printk("Data pushed\n");
			wake_up_interruptible(&char_device_wait_queue);
			break;
		case POP_DATA:
			if (copy_from_user(&user_data,(struct data __user *)arg, sizeof(struct data)))
				return -EFAULT;
			wait_event_interruptible(char_device_wait_queue, count >= user_data.length);

			for (i = 0; i < user_data.length; i++)
			{
				if (count == 0)
					break;

				if (copy_to_user(user_data.data + i,&queue_buffer[front],1))
				{
					return -EFAULT;
				}
				front = (front + 1) % queue_size;
				count--;
			}
			printk("Data popped\n");
			break;
		default:
			return -EINVAL;
	}
	return 0;
}
static struct file_operations fops = {
	.owner = THIS_MODULE,
	.open = char_device_open,
	.release = char_device_release,
	.unlocked_ioctl = my_ioctl,
};

static int __init char_device_init(void)
{
	dev_t dev;
	alloc_chrdev_region(&dev, 0, 1, DEVICE_NAME);
	major = MAJOR(dev);

	cdev_init(&char_device_cdev, &fops);
	cdev_add(&char_device_cdev, dev, 1);

	char_device_class = class_create(DEVICE_NAME);

	device_create(char_device_class, NULL, dev, NULL, DEVICE_NAME);
	init_waitqueue_head(&char_device_wait_queue);
	printk("driver loaded\n");
	return 0;
}

static void __exit char_device_exit(void)
{
	dev_t dev = MKDEV(major, 0);
	device_destroy(char_device_class, dev);
	class_destroy(char_device_class);
	cdev_del(&char_device_cdev);
	unregister_chrdev_region(dev, 1);
	printk("driver unloaded\n");
}

module_init(char_device_init);
module_exit(char_device_exit);

MODULE_LICENSE("GPL");
