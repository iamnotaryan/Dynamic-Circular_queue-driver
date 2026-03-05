# Dynamic Circular Queue Linux Character Device Driver

## Overview

This project implements a **Linux character device driver** that maintains a **dynamic circular queue inside kernel space**.
User-space programs communicate with the driver using **IOCTL system calls** to create the queue, push data into it, and pop data from it.

The driver also demonstrates **blocking behavior** using **wait queues**, meaning that if a process tries to read data when the queue is empty, it will sleep until another process pushes data into the queue.

This project was implemented and tested on **Fedora Linux running inside VirtualBox**.

---

## Features

* Dynamic queue allocation using IOCTL
* Circular queue implementation in kernel space
* Character device driver interface
* Communication between user space and kernel space
* Blocking read operation using wait queues
* Data transfer using `copy_from_user()` and `copy_to_user()`

---

## IOCTL Commands

| Command             | Description                         |
| ------------------- | ----------------------------------- |
| `SET_SIZE_OF_QUEUE` | Creates a queue of specified size   |
| `PUSH_DATA`         | Pushes data into the circular queue |
| `POP_DATA`          | Pops data from the queue            |

---

## Project Structure

```
.
├── char_device.c      # Kernel module implementing circular queue
├── Makefile           # Kernel module build file
├── configuration.c    # Sets queue size using IOCTL
├── insert.c           # Pushes data into the queue
├── read.c             # Pops data from the queue
└── README.md
```

---

## Building the Kernel Module

Compile the driver using:

```bash
make
```

This generates the kernel module:

```
char_device.ko
```

---

## Loading the Driver

Insert the module:

```bash
sudo insmod char_device.ko
```

Check device creation:

```bash
ls /dev/char_device
```

---

## Compiling User Programs

Compile the user-space programs:

```bash
gcc configuration.c -o configuration
gcc insert.c -o insert
gcc read.c -o read
```

---

## Running the Program

1. Create the queue

```bash
sudo ./configuration
```

2. Start the reader (this will block)

```bash
sudo ./read
```

3. Push data from another terminal

```bash
sudo ./insert
```

The reader will wake up and display the received data.

---

## Example Output

```
Received: hello
```

---

## Concepts Demonstrated

* Linux kernel module development
* Character device drivers
* Circular buffer data structures
* IOCTL communication
* Kernel/user memory copying
* Process synchronization using wait queues

---

## Demo Video

Screen recording of the full implementation process:

https://drive.google.com/file/d/11Q0T8aJ8xk4pW749BAckGyvbANaRR-0D/view?usp=sharing
---

## Author

Aryan Raj
