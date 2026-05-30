#include "hmm.h"

int input_element(int *frame_size, int *threshold, int *epoch, int *ref_len, int *ref_string)
{
    printf("Enter Total Frame Size (e.g., 4): ");
    if (scanf("%d", frame_size) != 1)
        return 1;

    printf("Enter Promotion Threshold (Reference count to enter LTM, e.g., 3): ");
    if (scanf("%d", threshold) != 1)
        return 1;

    printf("Enter Forget Epoch (Interval to clear reference bits, e.g., 5): ");
    if (scanf("%d", epoch) != 1)
        return 1;

    printf("Enter Reference String (space-separated integers, end with -1):\n");
    while (*ref_len < MAX_REF_LEN)
    {
        int val;
        if (scanf("%d", &val) != 1 || val == -1)
            break;
        ref_string[(*ref_len)++] = val;
    }

    if (*ref_len == 0)
    {
        printf("Error: Empty reference string.\n");
        return 1;
    }
    return 0;
}

int forget_routine(int i, int epoch, PagePool *stm_pool, PagePool *ltm_pool)
{
    if ((i + 1) % epoch == 0)
    {
        Page *curr = stm_pool->head;
        while (curr)
        {
            curr->ref_bit = 0;
            curr = curr->next;
        }
        curr = ltm_pool->head;
        while (curr)
        {
            curr->ref_bit = 0;
            curr = curr->next;
        }
        printf("  >> [NUR Forget Phase] Reference bits synchronized to 0.\n");
        return 1;
    }
    return 0;
}

void remove_victim(PagePool *ltm_pool)
{
    // 뒤에서부터 search (가장 안 쓰이는 애를 없앤다.)
    Page *victim = ltm_pool->tail;
    Page *ptr = ltm_pool->tail;

    while (ptr)
    {
        if (ptr->ref_bit == 0) // 최근 참조 안 됨.
        {
            if (victim->ref_bit == 1 || ptr->ref_count < victim->ref_count)
            {
                victim = ptr;
            }
        }
        ptr = ptr->prev;
    }

    if (victim->ref_bit == 1) // 싹 다 최근 참조일 경우.
    {
        ptr = ltm_pool->tail;
        while (ptr)
        {
            if (ptr->ref_count > victim->ref_count)
            {
                victim = ptr;
            }
            ptr = ptr->prev;
        }
    }

    printf("  >> [LTM Pool Full] Evicting Page %d from LTM.\n", victim->page_num);
    remove_node(ltm_pool, victim);
    free(victim);
}

void cleanup(PagePool *stm_pool, PagePool *ltm_pool)
{
    Page *curr = stm_pool->head;
    while (curr)
    {
        Page *next = curr->next;
        free(curr);
        curr = next;
    }
    curr = ltm_pool->head;
    while (curr)
    {
        Page *next = curr->next;
        free(curr);
        curr = next;
    }
}
