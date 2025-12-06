#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include "hello1.h"

MODULE_LICENSE("Dual BSD/GPL");
MODULE_AUTHOR("Converted by ChatGPT");
MODULE_DESCRIPTION("hello1 – provides print_hello() and time list");

struct hello_event {
    struct list_head list;
    ktime_t start;
    ktime_t end;
};

static LIST_HEAD(event_list);

void print_hello(void)
{
    struct hello_event *evt;

    evt = kmalloc(sizeof(*evt), GFP_KERNEL);
    if (!evt) {
        pr_err("hello1: memory allocation failed\n");
        return;
    }

    evt->start = ktime_get();

    pr_info("Hello, world!\n");

    evt->end = ktime_get();

    list_add_tail(&evt->list, &event_list);
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
    pr_info("hello1: loaded\n");
    return 0;
}

static void __exit hello1_exit(void)
{
    struct hello_event *evt, *tmp;
    int i = 0;

    list_for_each_entry_safe(evt, tmp, &event_list, list) {
        s64 delta = ktime_to_ns(ktime_sub(evt->end, evt->start));

        pr_info("hello1: call %d time = %lld ns\n", i++, delta);

        list_del(&evt->list);
        kfree(evt);
    }

    pr_info("hello1: unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
