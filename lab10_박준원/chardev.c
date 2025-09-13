/*
 *  chardev.c - Create an input/output character device
 */

#include <linux/kernel.h>	/* We're doing kernel work */
#include <linux/module.h>	/* Specifically, a module */
#include <linux/fs.h>
#include <asm/uaccess.h>	/* for get_user and put_user */
#include <linux/sched.h>
#include <linux/mm.h>
#include <asm/mman.h>
#include <linux/cdev.h>
#include <linux/delay.h>

#include "chardev.h"
#define DEVICE_NAME "chardev"

/* 
 * Is the device open right now? Used to prevent
 * concurent access into the same device 
 */
static int opened = 0;

/* 
 * This is called whenever a process attempts to open the device file 
 */
static int device_open(struct inode *inode, struct file *file)
{
#ifdef DEBUG
	pr_info("device_open(%p)\n", file);
#endif

	/* 
	 * We don't want to talk to two processes at the same time 
	 */
	if (opened)
		return -EBUSY;

	opened++;
	/*
	 * Initialize the message 
	 */
	try_module_get(THIS_MODULE);
	return 0;
}

static int device_release(struct inode *inode, struct file *file)
{
#ifdef DEBUG
	pr_info("device_release(%p,%p)\n", inode, file);
#endif

	/* 
	 * We're now ready for our next caller 
	 */
	opened--;

	module_put(THIS_MODULE);
	return 0;
}

/* 
 * This function is called whenever a process tries to do an ioctl on our
 * device file. We get two extra parameters (additional to the inode and file
 * structures, which all device functions get): the number of the ioctl called
 * and the parameter given to the ioctl function.
 *
 * If the ioctl is write or read/write (meaning output is returned to the
 * calling process), the ioctl call returns the output of this function.
 *
 */
long device_ioctl(struct file *file,	/* see include/linux/fs.h */
		  unsigned int ioctl_num,	/* number and param for ioctl */
		  unsigned long ioctl_param)
{
	msleep(100);
	pr_info("\n\n");
	char flags[4];
	char filename[50];
	struct vm_area_struct *vmlist, *vma;
	struct mm_struct *mm = current->mm;                                                VMA_ITERATOR(vmi, mm, 0);                                                          int total = 0;

	switch (ioctl_num) {
	/* fill the body with cases */

		case IOCTL_PROCINFO:
			printk("Process ID: %d\n", current->pid);
			printk("Process name: %s\n", current->comm);
			printk("Process code addr: %p ~ %p size: %dB\n", current->mm->end_code, current->mm->start_code, (current->mm->end_code - current->mm->start_code)/4);
			printk("Process data addr: %p ~ %p\n size: %dB", current->mm->end_data, current->mm->start_data, (current->mm->end_data - current->mm->start_data)/4);
			printk("Process heap addr: %p ~ %p size: %dB\n", current->mm->brk, current->mm->start_brk, (current->mm->brk - current->mm->start_brk)/4);
			printk("Process stack addr: %p\n", current->mm->start_stack);
			break;

		case IOCTL_CURMAP:
			for_each_vma(vmi, vmlist) {
				if (vmlist->vm_file)
					strcpy(filename, vmlist->vm_file->f_path.dentry->d_iname);
				else
					strcpy(filename, " [anon]");
				if (vmlist->vm_flags & VM_READ)
					flags[0] = 'r';
				if (vmlist->vm_flags & VM_WRITE)
					flags[0] = 'w';
				if (vmlist->vm_flags & VM_EXEC)
					flags[2] = 'x';
				printk("%016lx %dK %c%c%c %s\n", vmlist->vm_start, (vmlist->vm_end - vmlist->vm_start)/1024, flags[0], flags[1], flags[2], filename);
				unsigned long size = vmlist->vm_end - vmlist->vm_start;
				total = total + size;
			}
			 printk("total VMA address space %dK\n", total/1024);
			break;

			case IOCTL_VMAINFO:
				for_each_vma(vmi, vmlist) {                                                                if (vmlist->vm_file)                                                                       strcpy(filename, vmlist->vm_file->f_path.dentry->d_iname);                                                                                                    else                                                                                       strcpy(filename, " [anon]");                                               if (vmlist->vm_flags & VM_READ)                                                            flags[0] = 'r';                                                            if (vmlist->vm_flags & VM_WRITE)                                                           flags[0] = 'w';                                                            if (vmlist->vm_flags & VM_EXEC)                                                            flags[2] = 'x';                                                            printk("%016lx %dK %c%c%c %s\n", vmlist->vm_start, (vmlist->vm_end - vmlist->vm_start)/1024, flags[0], flags[1], flags[2], filename);
                                unsigned long size = vmlist->vm_end - vmlist->vm_start;
                                total = total + size;
                        }
                         printk("total VMA address space %dK\n", total/1024);
			 vma = find_vma(current->mm, current->mm->start_code);
			printk("code %016lx ~ %016lx %dK\n", vma->vm_end, vma->vm_start, (vma->vm_end - vma->vm_start)/1024);
			vma = find_vma(current->mm, current->mm->start_data);
			printk("data %016lx ~ %016lx %dK\n", vma->vm_end, vma->vm_start, (vma->vm_end - vma->vm_start)/1024);

			vma = find_vma(current->mm, current->mm->start_brk);
			printk("heap %016lx ~ %016lx %dK\n", vma->vm_end, vma->vm_start, (vma->vm_end - vma->vm_start)/1024);
			vma = find_vma(current->mm, current->mm->start_stack);
			printk("stack %016lx ~ %016lx %dK\n", vma->vm_end, vma->vm_start, (vma->vm_end - vma->vm_start)/1024);
						

			break;

	}

	pr_info("\n\n");

	return 0;
}

/* Module Declarations */

/* 
 * This structure will hold the functions to be called
 * when a process does something to the device we
 * created. Since a pointer to this structure is kept in
 * the devices table, it can't be local to
 * init_module. NULL is for unimplemented functions. 
 */
struct file_operations chardev_fops = {
	.unlocked_ioctl = device_ioctl,
	.open = device_open,
	.release = device_release,	/* a.k.a. close */
};

static struct class *chardev_class;
static struct cdev cdev;
#define chardev_major 295
#define chardev_minor 0

void chardev_cleanup_module(void)
{
	device_destroy(chardev_class, MKDEV(chardev_major, chardev_minor));
	unregister_chrdev_region(MKDEV(chardev_major, chardev_minor), 1);
	cdev_del(&cdev);
	class_destroy(chardev_class);
}

int chardev_init_module(void)
{
	struct device *chardev_reg_device;
	int ret;

	chardev_class = class_create(DEVICE_NAME);
	if (IS_ERR(chardev_class)) {
		ret = PTR_ERR(chardev_class);
		pr_warn("Failed to register class chardev\n");
		goto error0;
	}

	cdev_init(&cdev, &chardev_fops);
	cdev.owner = THIS_MODULE;
	ret = cdev_add(&cdev, MKDEV(chardev_major, chardev_minor), 1);
	if (ret) {
		pr_warn("Failed to add cdev for /dev/chardev\n");
		goto error1;
	}

	ret = register_chrdev_region(MKDEV(chardev_major, chardev_minor), 1, DEVICE_NAME);
	if (ret < 0) {
		pr_warn("can't get major/minor %d/%d\n", chardev_major, chardev_minor);
		goto error2;
	}

	chardev_reg_device = device_create(chardev_class, NULL, MKDEV(chardev_major, chardev_minor), NULL, DEVICE_NAME);

	if (IS_ERR(chardev_reg_device)) {
		pr_warn("Failed to create chardev device\n");
		goto error3;
	}

	return 0;

 error3:
	unregister_chrdev_region(MKDEV(chardev_major, chardev_minor), 1);
 error2:
	cdev_del(&cdev);
 error1:
	class_destroy(chardev_class);
 error0:

	return -EINVAL;
}

module_init(chardev_init_module);
module_exit(chardev_cleanup_module);

MODULE_LICENSE("GPL");
