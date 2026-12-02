#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/timekeeping.h>
#include <linux/uaccess.h>

#define PROC_NAME "tsulab"
#define SESSION_START_SEC 1799600400LL /* 11.01.2027 00:00 (UTC+7) */

static struct proc_dir_entry *tsu_entry;

static ssize_t read_session_time(struct file *filp, char __user *user_buf,
                                 size_t len, loff_t *ppos)
{
    time64_t remaining = SESSION_START_SEC - ktime_get_real_seconds();
    char out_buf[64];
    size_t buf_len;
    size_t to_copy;

    buf_len = scnprintf(out_buf, sizeof(out_buf),
                        "Time left until session: %lld seconds\n",
                        remaining > 0 ? (long long)remaining : 0LL);
    if (*ppos < 0 || *ppos >= (loff_t)buf_len)
        return 0;

    to_copy = min(len, buf_len - (size_t)*ppos);
    if (copy_to_user(user_buf, out_buf + *ppos, to_copy))
        return -EFAULT;

    *ppos += to_copy;
    return to_copy;
}

static const struct proc_ops tsu_proc_ops = {
    .proc_read = read_session_time,
};

static int __init tsu_mod_init(void)
{
    tsu_entry = proc_create(PROC_NAME, 0444, NULL, &tsu_proc_ops);
    if (!tsu_entry)
        return -ENOMEM;

    printk(KERN_INFO "Welcome to the Tomsk State University\n");
    return 0;
}

static void __exit tsu_mod_exit(void)
{
    proc_remove(tsu_entry);
    printk(KERN_INFO "Tomsk State University forever!\n");
}

module_init(tsu_mod_init);
module_exit(tsu_mod_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("TSU kernel module");
