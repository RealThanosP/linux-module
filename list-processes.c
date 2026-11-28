#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/sched/signal.h>

MODULE_DESCRIPTION("List current processes");
MODULE_AUTHOR("RealThanosP");
MODULE_LICENSE("GPL");

static int my_proc_init(void)
{
	struct task_struct *p; /* Needed for later **/
	rcu_read_lock();

	printk("Process list: \n");
	for_each_process(p) {
		printk("pid = %d; father_id = %d; name = %s; state=%c; nice=%d\n; ",
		       p->pid, p->parent->pid, p->comm, task_state_to_char(p),
		       task_nice(p));
	}

	rcu_read_unlock();

	return 0;
}

static void my_proc_exit(void)
{
	printk("Current process: pid = %d; name = %s\n", current->pid,
	       current->comm);
}

module_init(my_proc_init);
module_exit(my_proc_exit);
