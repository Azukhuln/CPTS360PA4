#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>

#define PROC_NAME "sysprog_counter"
#define BUFFER_SIZE 128
static int counter = 0;
static struct proc_dir_entry *proc_entry;
/* TODO: Implement this function */
static ssize_t proc_read(struct file *file, char __user *user_buffer,
                         size_t count, loff_t *pos)
{
    char buffer[BUFFER_SIZE];
    int length;

    if (*pos > 0){
        return 0;
    }
    
    length = snprintf(buffer, BUFFER_SIZE, "Counter value: %d\n", counter);

    if (copy_to_user(user_buffer, buffer, length)){
        return -EFAULT;
    }

    *pos = length;
        
    return length;
}
/* TODO: Implement this function */
static ssize_t proc_write(struct file *file, const char __user *user_buffer,
                          size_t count, loff_t *pos)
{
    
    char buffer[BUFFER_SIZE]; 

    if (count >= BUFFER_SIZE){
        return -EINVAL;
    }

    if(copy_from_user(buffer, user_buffer, count)){
        return -EFAULT;
    }
    buffer[count] = '\0';

    if(kstrtoint(buffer, 128, &counter) != 0){
        return -EINVAL;
    };

    return count;
}
//refine variables by evaluating remaining functions. 
static const struct proc_ops proc_file_ops = {
    .proc_read = proc_read,
    .proc_write = proc_write,
};
static int __init sysprog_init(void)
{
    proc_entry = proc_create(PROC_NAME, 0666, NULL, &proc_file_ops);
    if (!proc_entry)
    {
        return -ENOMEM;
    }
    printk(KERN_INFO "sysprog_counter module loaded\n");
    return 0;
}
static void __exit sysprog_exit(void)
{
    proc_remove(proc_entry);
    printk(KERN_INFO "sysprog_counter module unloaded\n");
}
module_init(sysprog_init);
module_exit(sysprog_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Systems Programming Course");
MODULE_DESCRIPTION("Basic kernel module with /proc interface");
