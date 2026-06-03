#include "btree.h"

/* create node */

btree_node* create_node(int t, int leaf)
{
    btree_node *node = malloc(sizeof(btree_node));

    node->keys = malloc(sizeof(void*) * (2*t-1));
    node->children = malloc(sizeof(btree_node*) * (2*t));

    node->leaf = leaf;
    node->n = 0;

    return node;
}

/* create tree */

btree create_btree(int t, size_t key_size,
                   btree_cmp_func cmp,
                   btree_print_func print)
{
    btree bt = malloc(sizeof(struct btree));

    bt->t = t;
    bt->key_size = key_size;
    bt->cmp = cmp;
    bt->print = print;

    bt->root = create_node(t,1);

    return bt;
}

/* search */

void* search_node(btree_node *node, const void *key,
                  btree_cmp_func cmp)
{
    int i = 0;

    while(i < node->n && cmp(key,node->keys[i]) > 0)
        i++;

    if(i < node->n && cmp(key,node->keys[i]) == 0)
        return node->keys[i];

    if(node->leaf)
        return NULL;

    return search_node(node->children[i],key,cmp);
}

void* search_key(btree bt, const void *key)
{
    return search_node(bt->root,key,bt->cmp);
}

/* split child */

void split_child(btree_node *parent, int i, int t)
{
    btree_node *y = parent->children[i];
    btree_node *z = create_node(t,y->leaf);

    z->n = t-1;

    for(int j=0;j<t-1;j++)
        z->keys[j] = y->keys[j+t];

    if(!y->leaf)
    {
        for(int j=0;j<t;j++)
            z->children[j] = y->children[j+t];
    }

    y->n = t-1;

    for(int j=parent->n;j>=i+1;j--)
        parent->children[j+1] = parent->children[j];

    parent->children[i+1] = z;

    for(int j=parent->n-1;j>=i;j--)
        parent->keys[j+1] = parent->keys[j];

    parent->keys[i] = y->keys[t-1];
    parent->n++;
}

/* insert non full */

void insert_nonfull(btree_node *node, const void *key,
                    btree bt)
{
    int i = node->n-1;

    if(node->leaf)
    {
        while(i>=0 && bt->cmp(key,node->keys[i])<0)
        {
            node->keys[i+1] = node->keys[i];
            i--;
        }

        void *k = malloc(bt->key_size);
        memcpy(k,key,bt->key_size);

        node->keys[i+1] = k;
        node->n++;
    }
    else
    {
        while(i>=0 && bt->cmp(key,node->keys[i])<0)
            i--;

        i++;

        if(node->children[i]->n == 2*bt->t-1)
        {
            split_child(node,i,bt->t);

            if(bt->cmp(key,node->keys[i])>0)
                i++;
        }

        insert_nonfull(node->children[i],key,bt);
    }
}

/* insert key */

void insert_key(btree bt, const void *key)
{
    btree_node *r = bt->root;

    if(r->n == 2*bt->t-1)
    {
        btree_node *s = create_node(bt->t,0);

        bt->root = s;
        s->children[0] = r;

        split_child(s,0,bt->t);

        insert_nonfull(s,key,bt);
    }
    else
    {
        insert_nonfull(r,key,bt);
    }
}

/* inorder display */

void display_node(btree_node *node, btree bt)
{
    int i;

    for(i=0;i<node->n;i++)
    {
        if(!node->leaf)
            display_node(node->children[i],bt);

        bt->print(node->keys[i]);
    }

    if(!node->leaf)
        display_node(node->children[i],bt);
}

void display_btree(btree bt)
{
    display_node(bt->root,bt);
}

/* height */

int height_node(btree_node *node)
{
    if(node->leaf)
        return 1;

    return 1 + height_node(node->children[0]);
}

int btree_height(btree bt)
{
    return height_node(bt->root);
}

/* count */

int count_node(btree_node *node)
{
    int c = node->n;

    if(!node->leaf)
    {
        for(int i=0;i<=node->n;i++)
            c += count_node(node->children[i]);
    }

    return c;
}

int btree_count(btree bt)
{
    return count_node(bt->root);
}

/* destroy */

void destroy_node(btree_node *node, int t)
{
    if(!node->leaf)
    {
        for(int i=0;i<=node->n;i++)
            destroy_node(node->children[i],t);
    }

    free(node->keys);
    free(node->children);
    free(node);
}

btree destroy_btree(btree bt)
{
    destroy_node(bt->root,bt->t);
    free(bt);
    return NULL;
}