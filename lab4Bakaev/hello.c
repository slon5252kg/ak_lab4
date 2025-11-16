/*
 * Copyright (c) 2017, GlobalLogic Ukraine LLC
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    This product includes software developed by the GlobalLogic.
 * 4. Neither the name of the GlobalLogic nor the
 *    names of its contributors may be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY GLOBALLOGIC UKRAINE LLC ``AS IS`` AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL GLOBALLOGIC UKRAINE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>

MODULE_AUTHOR("Serhii Popovych <serhii.popovych@globallogic.com>");
MODULE_DESCRIPTION("Hello, world in Linux Kernel Training (modified by Bakaev)");
MODULE_LICENSE("Dual BSD/GPL");

static uint times = 1;
module_param(times, uint, 0);
MODULE_PARM_DESC(times, "Number of times to print message");


struct event {
  struct list_head list;
  ktime_t t;
};

static LIST_HEAD(events);

static int __init hello_init(void)
{
  struct event *e;
  int i;

  if (!times || (times >= 5 && times <= 10))
    printk(KERN_WARNING "Weird parameter value: %u\n", times);

  if (times > 10) {
    printk(KERN_ERR "Too large times value: %u\n", times);
    return -EINVAL;
  }

  for (i = 0; i < times; i++) {
    e = kmalloc(sizeof(*e), GFP_KERNEL);
    if (!e)
      return -ENOMEM;

    e->t = ktime_get();
    list_add_tail(&e->list, &events);

    printk(KERN_INFO "hello: message %d\n", i + 1);
  }

  return 0;
}

static void __exit hello_exit(void)
{
  struct event *e, *tmp;

  list_for_each_entry_safe(e, tmp, &events, list) {
    printk(KERN_INFO "exit time: %lld ns\n", ktime_to_ns(e->t));
    kfree(e);
  }

  printk(KERN_INFO "Module removed.\n");
}

module_init(hello_init);
module_exit(hello_exit);
