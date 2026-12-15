#include <stdio.h>
#include "ll.h"

extern inline void ll_node_remove(struct ll_node *node);

void ll_node_clear(struct ll_node *list,
                   void (*destroy)(void *))
{
    LL_NODE_FOREACH(list) {
        ll_node_remove(currp);
        destroy(currp->obj);
    }
}

extern inline void ll_node_insert(struct ll_node *prev,
                                  struct ll_node *node,
                                  struct ll_node *next);

void ll_node_add_tail(struct ll_node *list,
                      struct ll_node *node)
{
    ll_node_insert(list->prev, node, list);
}

extern inline void ll_node_init(struct ll_node *node,
                                void *obj);
