#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/ktime.h>
#include <linux/errno.h>
#include <linux/bug.h>    

MODULE_AUTHOR("Serhii Popovych <serhii.popovych@globallogic.com>");
MODULE_DESCRIPTION("Hello, world in Linux Kernel Training with list & time");
MODULE_LICENSE("Dual BSD/GPL");


static unsigned int repeats = 1;
module_param(repeats, uint, 0444);
MODULE_PARM_DESC(repeats,
		 "How many times to print 'Hello, world!' (default = 1)");

struct hello_event {
	struct list_head list;
	ktime_t ts;
};

static LIST_HEAD(hello_list_head);

static unsigned int fail_index = 4;  
module_param(fail_index, uint, 0444); 

static int __init hello_init(void)
{
    unsigned int i;

    BUG_ON(repeats > 10);

    if (repeats == 0) {
        pr_warn("hello: repeats == 0 (warning)\n");
    } else if (repeats >= 5) {
        pr_warn("hello: repeats between 5 and 10 (warning)\n");
    }

    for (i = 0; i < repeats; i++) {
        struct hello_event *evt;

        if (repeats == 6 && i == 2) {
            pr_err("hello: SIMULATED kmalloc failure at i=2 (repeats=6)\n");
            evt = NULL;
        } else {
            evt = kmalloc(sizeof(*evt), GFP_KERNEL);
        }

        if (!evt) {
            pr_emerg("hello: kmalloc returned NULL — simulating error\n");
            return -ENOMEM;
        }

        evt->ts = ktime_get();
        list_add_tail(&evt->list, &hello_list_head);

        pr_emerg("Hello, world! (%u/%u)\n", i + 1, repeats);
    }

    return 0;
}


static void __exit hello_exit(void)
{
	while (!list_empty(&hello_list_head)) {
		struct hello_event *evt;
		s64 ns;

		evt = list_first_entry(&hello_list_head,
				       struct hello_event,
				       list);

		ns = ktime_to_ns(evt->ts);

		pr_info("hello: event time = %lld ns\n",
		       (long long)ns);

		list_del(&evt->list);
		kfree(evt);
	}

	pr_info("hello: module unloaded\n");
}

module_init(hello_init);
module_exit(hello_exit);
