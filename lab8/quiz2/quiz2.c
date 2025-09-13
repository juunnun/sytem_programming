#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/slab.h>
#include <linux/sched.h>
#include <linux/workqueue.h>
#include <linux/interrupt.h>
#include <asm/io.h>
#include <linux/delay.h>

extern void countOne(int);
extern void countOne(int);
extern void countOne(int);
extern void countOne(int);

#include "sbuf.h"

/* create an empty, bounded, shared FIFO buffer with n slots */
extern void sbuf_init(sbuf_t * sp, int n);

/* clean up buffer sp */
extern void sbuf_deinit(sbuf_t * sp);

/* insert item onto the rear of shared buffer sp */
extern void sbuf_insert(sbuf_t * sp, int item);

/* remove and return the first item from buffer sp */
extern int sbuf_remove(sbuf_t * sp);

#define SBUFSIZE 3
#define NUM_SBUF 1
#define NUM_THREADS 1

static struct task_struct **pthreads;
static struct task_struct **cthreads;
static int exit_flag = 0, enqueue_flag = 0, dequeue_flag = 0;
sbuf_t *sbufs = NULL;

/*
 * declare three tasklets (Esc, F2, F3)
 */
static void f2_func(struct tasklet_struct *unused);
static void f3_func(struct tasklet_struct *unused);
static void esc_func(struct tasklet_struct *unused);

DECLARE_TASKLET(f3, f3_func);
DECLARE_TASKLET(esc, esc_func);
DECLARE_TASKLET(f2, f2_func);

/*
 * declare three tasklet functions (Esc, F2, F3)
 */

static void f2_func(struct tasklet_struct *unused){
	enqueue_flag = 1;
	pr_info("TASKLET You pressed F2\n");
}
static void f3_func(struct tasklet_struct *unused){
	dequeue_flag = 1;
	pr_info("TASKLET You pressed F3\n");
}
static void esc_func(struct tasklet_struct *unused){
	exit_flag = 1;
	pr_info("TASKLET You pressed ESC\n");
}

irqreturn_t irq_handler(int irq, void *dev_id)
{
	/*
	 * This variables are static because they need to be
	 * accessible (through pointers) to the bottom half routine.
	 */

	static unsigned char scancode;
	unsigned char status;
	scancode = inb(0x60);
	status = inb(0x64);
	
	if(scancode == 0x01){
		tasklet_schedule(&esc);
		pr_info("! You pressed ESC\n");
	}
	else if (scancode == 0x3c){
		tasklet_schedule(&f2);
		pr_info("! You pressed F2\n");
		
	}
	else if(scancode == 0x3D){
		tasklet_schedule(&f3);
		pr_info("! You pressed F3\n");
	}

	/*
	 * Read keyboard status
	 */
	return IRQ_HANDLED;
}

static int producer(void *arg)
{
	int i = 0;
	while (1) {
		/*
		 * exit or insert
		 */
		pr_info("enqueue_flag: %d\n", enqueue_flag);
		if(enqueue_flag){
			sbuf_insert(&sbufs[0], i);
			pr_info("Producer enqueued item: %d\n", i);
			i++;
			enqueue_flag = 0;
		}
		if(exit_flag){
			pr_info("Producer has terminated\n");
			return 0;
		}
		if(!kthread_should_stop()){
			pr_info("sososo\n");
			return 0;
		}
		msleep(1000);
	}
}

static int consumer(void *arg)
{
	int item;
	while (1) {
		/*
		 * exit or remove
		 */
		if(dequeue_flag){
			item = sbuf_remove(&sbufs[0]);
			pr_info("Consumer dequeued item: %d\n", item);
			dequeue_flag = 0;
		}
		if(exit_flag){
			pr_info("Consumer has terminated\n");
			return 0;
		}
		if(!kthread_should_stop()){
			pr_info("sososo\n");
			return 0;
		}
		msleep(100);
	}

}

static int simple_init(void)
{

	pthreads = (struct task_struct **)kmalloc(sizeof(struct task_struct *) * NUM_THREADS, GFP_KERNEL);
	cthreads = (struct task_struct **)kmalloc(sizeof(struct task_struct *) * NUM_THREADS, GFP_KERNEL);
	sbufs = (sbuf_t *) kmalloc(sizeof(sbuf_t) * NUM_SBUF, GFP_KERNEL);

	sbuf_init(&sbufs[0], SBUFSIZE);
	/* create a producer */
	/* create a consumer */
	request_irq(1, irq_handler, IRQF_SHARED, "r", (void *)irq_handler);
	pthreads[0] = kthread_run(producer, NULL, "c");
	cthreads[0] = kthread_run(consumer, NULL, "p");

	return 0;
}

static void simple_exit(void)
{
	/*
	 * free irq, free tasklet
	 */
	free_irq(1, (void *)irq_handler);
	tasklet_kill(&f2);
	tasklet_kill(&f3);
	tasklet_kill(&esc);
	kthread_stop(pthreads[0]);
	kthread_stop(cthreads[0]);
	kfree(pthreads);
	kfree(cthreads);
	kfree(sbufs);
}

module_init(simple_init);	// 모듈 생성될 때 simpel_init 함수 호출
module_exit(simple_exit);	// 모듈 생성될 때 simpel_exit 함수 호출

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Simple Module");
MODULE_AUTHOR("KOO");
