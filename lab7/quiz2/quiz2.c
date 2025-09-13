#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/slab.h>

#include "sbuf.h"

/* create an empty, bounded, shared FIFO buffer with n slots */
extern void sbuf_init(sbuf_t * sp, int n);

/* clean up buffer sp */
extern void sbuf_deinit(sbuf_t * sp);

/* insert item onto the rear of shared buffer sp */
extern void sbuf_insert(sbuf_t * sp, int item);

/* remove and return the first item from buffer sp */
extern int sbuf_remove(sbuf_t * sp);

#define ITEMS 30
#define SBUFSIZE 3
#define NUM_SBUF 1
#define NUM_THREADS 1

static struct task_struct *pthreads;
static struct task_struct *cthreads;
sbuf_t *sbufs = NULL;

static int producer(void *arg)
{
	// insert 0-29 integers
	while (!kthread_should_stop()){
		int i;
		for(i=0;i<30;i++)
			sbuf_insert(sbufs, i);
		printk("Producer done\n");
	}
	return 0;
}

static int consumer(void *arg)
{
	// remove 30 items and print each item
	while(!kthread_should_stop()){
		int item;
		item = sbuf_remove(sbufs);
		printk("consumer item %d\n", item); 
	}
	printk("Consumer done\n");
	return 0;
}

static int simple_init(void)
{
	// init 1 sbuf
	// create 1 producer, 1 consumer
	sbufs = kmalloc (sizeof(sbuf_t), GFP_KERNEL);
	sbuf_init(sbufs, 3);
	pthreads = kthread_run(producer, NULL, "SYS1");
	cthreads = kthread_run(consumer, NULL, "SYS2");
	return 0;
	
}

static void simple_exit(void)
{
	// deinit sbuf
	sbuf_deinit(sbufs);
	if(pthreads)
		kthread_stop(pthreads);
	if(cthreads)
		kthread_stop(cthreads);
	
}

module_init(simple_init);
module_exit(simple_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Simple Module");
MODULE_AUTHOR("KOO");
printk(KERN_INFO "consumer item %d = %d from queue 1\n", i,a);

printk(KERN_INFO "consumer item %d = %d from queue 1\n", i,a);

int a = sbuf_tryremove(sbufs);                                             
if(a == -1){
	int b = sbuf_tryremove(sbufs1);
	if(b == -1){
		int c = sbuf_tryremove(sbufs2);
		if(c == -1){
			int d = sbuf_tryremove(sbufs3);
			if(d == -1){
				i--;
				continue;
			}
			else printk(KERN_INFO "consumer item %d = %d from queue 4\n", i,d);
		}
		else printk(KERN_INFO "consumer item %d = %d from queue 3\n", i,c);

	}
	else printk(KERN_INFO "consumer item %d = %d from queue 2\n", i,b);
}
else printk(KERN_INFO "consumer item %d = %d from queue 1\n", i,a);