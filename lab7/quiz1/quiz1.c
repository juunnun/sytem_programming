#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/delay.h>

static struct task_struct *thread_st;
// Function executed by kernel thread
static int thread_fn(void *unused)
{
	// print msg every 5 second until removing a module
	while(!kthread_should_stop()){
		ssleep(5);
		printk("Thread Running\n");
	}
	return 0;
	
}

// Module Initialization
static int __init init_thread(void)
{
	// create timer thread
	printk("Creating Thread\n");
	thread_st = kthread_run(thread_fn, NULL, "SYS");
	if (thread_st) printk(KERN_INFO "Thread created Successfully\n");
	else printk(KERN_ERR "Thread creation failed\n");
	return 0;
}

// Module Exit
static void __exit cleanup_thread(void)
{
	// stop kernel thread
	if(thread_st){
		printk("Cleaning Up");
		kthread_stop(thread_st);
	}
}

MODULE_LICENSE("GPL");
module_init(init_thread);
module_exit(cleanup_thread);
