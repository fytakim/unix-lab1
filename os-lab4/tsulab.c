#include <linux/delay.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/random.h>
#include <linux/workqueue.h>

#define WORK_COUNT 4

struct lab_work {
	struct work_struct work;
	unsigned int id, stages, delay_ms;
	bool cancel_requested;
};

static struct workqueue_struct *queue;
static struct lab_work items[WORK_COUNT];

static void lab_work_handler(struct work_struct *work)
{
	struct lab_work *item = container_of(work, struct lab_work, work);
	unsigned int stage;

	for (stage = 0; stage < item->stages; ++stage) {
		if (READ_ONCE(item->cancel_requested)) {
			pr_info("tsulab: work %u cancelled at %u/%u\n", item->id, stage + 1, item->stages);
			return;
		}
		pr_info("tsulab: work %u stage %u/%u\n", item->id, stage + 1, item->stages);
		msleep(item->delay_ms);
	}
	pr_info("tsulab: work %u finished\n", item->id);
}

static int __init tsulab_init(void)
{
	unsigned int i;
	queue = alloc_workqueue("tsulab_queue", WQ_UNBOUND, 2);
	if (!queue)
		return -ENOMEM;
	for (i = 0; i < WORK_COUNT; ++i) {
		items[i] = (struct lab_work){
			.id = i + 1,
			.stages = 2 + get_random_u32_below(4),
			.delay_ms = 1000 + get_random_u32_below(1000),
		};
		INIT_WORK(&items[i].work, lab_work_handler);
		queue_work(queue, &items[i].work);
	}
	pr_info("tsulab: loaded, %d works queued\n", WORK_COUNT);
	return 0;
}

static void __exit tsulab_exit(void)
{
	unsigned int i;
	for (i = 0; i < WORK_COUNT; ++i) {
		WRITE_ONCE(items[i].cancel_requested, true);
		if (cancel_work_sync(&items[i].work))
			pr_info("tsulab: work %u cancelled before start\n", items[i].id);
	}
	destroy_workqueue(queue);
	pr_info("tsulab: all works finished or cancelled, unloaded\n");
}

module_init(tsulab_init);
module_exit(tsulab_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("TSU Lab 4 workqueue module");
