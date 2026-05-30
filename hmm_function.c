#include "hmm.h"

void init_pool(PagePool *pool, int capacity)
{
    pool->head = NULL;
    pool->tail = NULL;
    pool->size = 0;
    pool->capacity = capacity;
}

Page *init_node(int current_page)
{
    Page *new_page = (Page *)malloc(sizeof(Page));
    new_page->page_num = current_page;
    new_page->ref_count = 1;
    new_page->ref_bit = 1;
    new_page->next = NULL;
    new_page->prev = NULL;
    return new_page;
}

void remove_node(PagePool *pool, Page *node)
{
    if (!node)
        return;
    if (node->prev)
        node->prev->next = node->next;
    else
        pool->head = node->next;

    if (node->next)
        node->next->prev = node->prev;
    else
        pool->tail = node->prev;

    node->next = NULL;
    node->prev = NULL;
    pool->size--;
}

void push_front(PagePool *pool, Page *node)
{
    if (!node)
        return;
    node->next = pool->head;
    node->prev = NULL;
    if (pool->head)
    {
        pool->head->prev = node;
    }
    pool->head = node;
    if (!pool->tail)
    {
        pool->tail = node;
    }
    pool->size++;
}

Page *search_page(PagePool *pool, int page_num)
{
    Page *curr = pool->head;
    while (curr)
    {
        if (curr->page_num == page_num)
            return curr;
        curr = curr->next;
    }
    return NULL;
}

void print_pools(PagePool *stm, PagePool *ltm) // 상태 출력
{
    printf("[STM Pool (%d/%d)]: ", stm->size, stm->capacity); // 단기 기억 풀
    Page *curr = stm->head;
    while (curr)
    {
        printf("%d(c:%d,b:%d) ", curr->page_num, curr->ref_count, curr->ref_bit);
        curr = curr->next;
    }
    printf("\n[LTM Pool (%d/%d)]: ", ltm->size, ltm->capacity); // 장기 기억 풀
    curr = ltm->head;
    while (curr)
    {
        printf("%d(c:%d,b:%d) ", curr->page_num, curr->ref_count, curr->ref_bit);
        curr = curr->next;
    }
    printf("\n");
}
