#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/sched/signal.h>

MODULE_DESCRIPTION("List the children of a process");
MODULE_AUTHOR("RealThanosP");
MODULE_LICENSE("GPL");

static int pid = -1;
module_param(pid, int, 0444);
MODULE_PARM_DESC(pid, "PID of the parent process");

static int my_proc_init(void)
{
	struct task_struct *child;
	struct task_struct *parent = NULL;
	struct task_struct *p;

	if (pid <= 0) {
		printk("list-children: supply a positive pid parameter\n");
		return -EINVAL;
	}

  // Find the process with the pid we want
	for_each_process(p) {
		if (p->pid == pid) {
			parent = p;
			break;
		}
	}

	if (!parent) {
		printk("list-children: process %d not found\n", pid);
		return -ESRCH;
	}

	printk("list-children: Listing children of PID %d:\n", pid);
  list_for_each_entry(child, &parent->children, sibling){
    printk("list-children: childPID= %d; name=%s\n", child->pid, child->comm);
  }

	return 0;
}

static void my_proc_exit(void)
{
	printk("list-children: unloaded\n");
}

module_init(my_proc_init);
module_exit(my_proc_exit);
