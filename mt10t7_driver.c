#include <linux/module.h>
#include <linux/init.h>
#include <linux/gpio.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/gpio.h>
#include <linux/delay.h>
#include <linux/device.h>
#include "conf_table.h"

#define MAX_POS 10

MODULE_LICENSE("GPL");
MODULE_AUTHOR("CIRK");
MODULE_DESCRIPTION("simple irq driver");

/* Pinout for LCD Display */
unsigned int gpios[] = {
    42,  // A0
    157, //~WR2
    156, // WR1
    154, // DB3
    131, // DB2
    147, // DB1
    148, // DB0
};
char *names[] = {
    "A0",
    "~WR2",
    "WR1",
    "DB3",
    "DB2",
    "DB1",
    "DB0",
};

static char buffer[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

static void setData(uint8_t data);
static void setAddr(uint8_t addr);
static void setFullDisplay(void);
// static void block(void);
static void unblock(void);
static void reset(void);
static void writeDBPins(uint8_t data);

static int my_open(struct inode *device_file, struct file *instance);
static int my_release(struct inode *device_file, struct file *instance);
static ssize_t my_read(struct file *File, char *user_buffer, size_t count, loff_t *offs);
static ssize_t my_write(struct file *File, const char *user_buffer, size_t count, loff_t *offs);

static struct file_operations fops = {
    .open = my_open,
    .release = my_release,
    .read = my_read,
    .write = my_write,
};

static dev_t dev;
static struct class *my_class;
static struct cdev my_cdev;

static int my_init(void)
{
    int ret;
    int i;
    ret = alloc_chrdev_region(&dev, 0, 1, "mt10t7");
    if (ret < 0)
    {
        pr_err("Unable to locate driver\n");
        return -1;
    }

    my_class = class_create(THIS_MODULE, "mt-10t7_class");
    if (my_class == NULL)
    {
        pr_err("Unable to locate class\n");
        goto ClassError;
    }

    if (device_create(my_class, NULL, dev, NULL, "mt-10t7") == NULL)
    {
        pr_err("Unable to create device file\n");
        goto FileError;
    }

    cdev_init(&my_cdev, &fops);

    ret = cdev_add(&my_cdev, dev, 1);
    if (ret < 0)
    {
        pr_err("Unable to add cdev\n");
        goto CdevError;
    }

    for (i = 0; i < sizeof(gpios) / sizeof(gpios[0]); i++)
    {
        ret = gpio_request(gpios[i], names[i]);
        if (ret)
        {
            pr_err("Unable to config gpio %s\n", names[i]);
            goto GpioInitError;
        }
        ret = gpio_direction_output(gpios[i], 0);
        if (ret)
        {
            pr_err("Unable to set gpio %s direction\n", names[i]);
            goto GpioInitError;
        }
    }
    i = 9;
    reset();

    return 0;

GpioInitError:
    for (; i >= 0; i--)
        gpio_free(gpios[i]);
CdevError:
    device_destroy(my_class, dev);
FileError:
    class_destroy(my_class);
ClassError:
    unregister_chrdev_region(dev, 1);
    return -1;
}

static int my_open(struct inode *device_file, struct file *instance)
{
    pr_info("mt-10t7 driver opened\n");
    return 0;
}

static int my_release(struct inode *device_file, struct file *instance)
{
    pr_info("mt-10t7 driver closed\n");
    return 0;
}

/***
 * @brief read current data
 */
static ssize_t my_read(struct file *File, char *user_buffer, size_t count, loff_t *offs)
{
    int not_copied;
    int to_copy;
    int delta;

    to_copy = min(count, sizeof(buffer) - (size_t)*offs);
    if (to_copy < 0)
    {
        return 0;
    }
    not_copied = copy_to_user(user_buffer, buffer, to_copy);
    delta = to_copy - not_copied;
    *offs += delta;

    return delta;
}

/***
 * @brief set new data
 */
static ssize_t my_write(struct file *File, const char *user_buffer, size_t count, loff_t *offs)
{
    int not_copied;
    int to_copy;
    int delta;
    pr_info("Write started\n");

    to_copy = min(count, sizeof(buffer) - (size_t)*offs);
    if (to_copy < 0)
    {
        return 0;
    }
    not_copied = copy_from_user(buffer, user_buffer, to_copy);
    delta = to_copy - not_copied;
    *offs += delta;

    setFullDisplay();
    return delta;
}

static void my_exit(void)
{
    int i;
    reset();

    for (i = 0; i < sizeof(gpios) / sizeof(gpios[0]); i++)
    {
        gpio_set_value(gpios[i], 0);
        gpio_free(gpios[i]);
    }

    cdev_del(&my_cdev);
    device_destroy(my_class, dev);
    class_destroy(my_class);
    unregister_chrdev_region(dev, 1);
}

module_init(my_init);
module_exit(my_exit);

static void setData(uint8_t data)
{
    gpio_set_value(gpios[0], 1);
    writeDBPins(data);
}

static void setAddr(uint8_t addr)
{
    gpio_set_value(gpios[0], 0);
    writeDBPins(addr);
}

static void writeDBPins(uint8_t data)
{
    uint8_t vals[8];
    int i = 0;

    if ((data >= 0x30) && (data <= 0x7A))
    {
        data = table[data - 0x30];
    }
    if (data == 0x2E)
    {
        data = 0x10;
    }

    for (i = 0; i < 8; i++)
    {
        vals[i] = (data >> i) & 0x1;
    }
    gpio_set_value(gpios[1], 0);

    for (i = 0; i < 2; i++)
    {
        gpio_set_value(gpios[6], vals[4 * i]);
        gpio_set_value(gpios[5], vals[4 * i + 1]);
        gpio_set_value(gpios[4], vals[4 * i + 2]);
        gpio_set_value(gpios[3], vals[4 * i + 3]);

        gpio_set_value(gpios[2], 1);
        usleep_range(2, 3);
        gpio_set_value(gpios[2], 0);
    }
}

static void setFullDisplay(void)
{
    int i;
    setAddr(0x0);
    for (i = 0; i < sizeof(buffer) / sizeof(buffer[0]); i++)
    {
        setData(buffer[i]);
    }
}

// static void block(void)
// {
//     setAddr(0xF);
//     setData(0x0);
// }

static void unblock(void)
{
    setAddr(0xF);
    setData(0x11);
}

static void reset(void)
{
    int i;
    unblock();
    setAddr(0x0);
    for (i = 0; i < MAX_POS; i++)
    {
        setData(0x0);
    }
}
