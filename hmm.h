#ifndef HMM_H
#define HMM_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_REF_LEN 1000

typedef struct Page
{
    int page_num;
    int ref_count; // 참조 카운트
    int ref_bit;   // 참조 비트 (망각용)
    struct Page *next;
    struct Page *prev;
} Page;

typedef struct pool // stack형태로 구현.
{
    Page *head;
    Page *tail;
    int size;
    int capacity;
} PagePool;

// hmm_function
void init_pool(PagePool *pool, int capacity);
Page *init_node(int current_page);
void remove_node(PagePool *pool, Page *node);
void push_front(PagePool *pool, Page *node);
Page *search_page(PagePool *pool, int page_num);
void print_pools(PagePool *stm, PagePool *ltm);

// hmm_sub
int input_element(int *frame_size, int *threshold, int *epoch, int *ref_len, int *ref_string);
int forget_routine(int i, int epoch, PagePool *stm_pool, PagePool *ltm_pool);
void remove_victim(PagePool *ltm_pool);
void cleanup(PagePool *stm_pool, PagePool *ltm_pool);

#endif