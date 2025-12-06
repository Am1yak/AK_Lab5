#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/errno.h>
#include "hello1.h"

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("Converted by ChatGPT");
MODULE_DESCRIPTION("hello2 – calls print_hello() from hello1");

static unsigned int repeats = 1;
module_param(repeats, uint, 0444);
MODULE_PARM_DESC(repeats, "How many times to print Hello");

static int __init hello2_init(void)
{
    unsigned int i;

    if (repeats == 0) {
        pr_warn("hello2: repeats == 0\n");
    } else if (repeats > 10) {
        pr_err("hello2: repeats > 10, refusing to load\n");
        return -EINVAL;
    } else if (repeats >= 5) {
        pr_warn("hello2: repeats between 5 and 10\n");
    }

    pr_info("hello2: loading with repeats = %u\n", repeats);

    for (i = 0; i < repeats; i++)
        print_hello();

    return 0;
}

static void __exit hello2_exit(void)
{
    pr_info("hello2: unloaded\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
