#include "hmm.h"

int main()
{
    int frame_size = 0;
    int threshold = 3; // HMM unique input: 장기 기억풀로 넘어갈 기준치
    int epoch = 5;     // HMM unique input: 망각법칙처럼 ref_bit를 청소할 주기.
    char ref_input[MAX_REF_LEN];
    int ref_string[MAX_REF_LEN]; // 받아온 인풋
    int ref_len = 0;             // ref_string 길이.

    printf("=========================================================\n");
    printf(" HMM (Human Memory Mechanism) Page Replacement Simulator \n");
    printf("=========================================================\n");

    if (input_element(&frame_size, &threshold, &epoch, &ref_len, ref_string))
        return 1;

    int stm_capacity = frame_size / 2;
    if (stm_capacity < 1)
        stm_capacity = 1;
    int ltm_capacity = frame_size - stm_capacity;

    PagePool stm_pool;
    PagePool ltm_pool;
    init_pool(&stm_pool, stm_capacity);
    init_pool(&ltm_pool, ltm_capacity);

    int hits = 0;
    int faults = 0;
    int total_stm_to_ltm_promotions = 0;
    int total_nur_bit_resets = 0;

    clock_t start_time = clock();
    double simulated_delay_ms = 0.0;

    printf("\n--- Execution Trace ---\n");

    for (int i = 0; i < ref_len; i++)
    {
        int current_page = ref_string[i];
        printf("[%d] Accessing Page %d:\n", i + 1, current_page);

        if (forget_routine(i, epoch, &stm_pool, &ltm_pool))
        {
            total_nur_bit_resets++;
            simulated_delay_ms += 0.05;
        }

        // 지금 pool에 찾고자 하는 페이지가 있는지 확인.
        Page *page_node = search_page(&stm_pool, current_page);
        bool is_in_stm = (page_node != NULL);

        if (!is_in_stm)
            page_node = search_page(&ltm_pool, current_page);

        if (page_node != NULL) // hit
        {
            hits++;
            page_node->ref_count++;
            page_node->ref_bit = 1;
            simulated_delay_ms += 0.01;
            printf(" -> HIT! (Ref Count: %d)\n", page_node->ref_count);

            if (is_in_stm)
            {
                if (page_node->ref_count >= threshold) // 장기메모리로 승격 가능.
                {
                    remove_node(&stm_pool, page_node);

                    // LTM Pool Eviction Check if full
                    if (ltm_pool.size >= ltm_pool.capacity)
                    {
                        remove_victim(&ltm_pool); // ltm에서 비우기.
                        simulated_delay_ms += 0.5;
                    }
                    push_front(&ltm_pool, page_node);
                    total_stm_to_ltm_promotions++;
                    printf("  >> [Promotion] Page %d promoted to LTM Pool.\n", page_node->page_num);
                }
                else // 단기메모리에 남는 경우.
                {
                    remove_node(&stm_pool, page_node);
                    push_front(&stm_pool, page_node);
                }
            }
            else // 장기 기억에서 히트
            {
                remove_node(&ltm_pool, page_node);
                push_front(&ltm_pool, page_node);
            }
        }
        else // page fault
        {
            faults++;
            simulated_delay_ms += 2.5;
            printf("  -> PAGE FAULT!\n");

            Page *new_page = init_node(current_page);
            if (stm_pool.size >= stm_pool.capacity)
            {
                Page *victim = stm_pool.tail;
                printf("  >> [STM Pool Full] Evicting Page %d via LRU rule.\n", victim->page_num);
                remove_node(&stm_pool, victim);
                free(victim);
                simulated_delay_ms += 0.5;
            }
            push_front(&stm_pool, new_page);
        }

        print_pools(&stm_pool, &ltm_pool);
        printf("---------------------------------------------------------\n");
    }

    clock_t end_time = clock();
    double cpu_execution_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC * 1000.0;
    double fault_rate = ((double)faults / ref_len) * 100.0;

    // 3. Final Outputs
    printf("\n=========================================================\n");
    printf("                    SIMULATION RESULTS                   \n");
    printf("=========================================================\n");
    printf(" Total Page Accesses       : %d\n", ref_len);
    printf(" Total Page Hits           : %d\n", hits);
    printf(" Total Page Faults         : %d\n", faults);
    printf(" Page Fault Rate           : %.2f %%\n", fault_rate);
    printf(" Pure CPU Execution Time   : %.4f ms\n", cpu_execution_time);
    printf(" Simulated Latency Delay   : %.2f ms\n", simulated_delay_ms);
    printf(" HMM Total Operational Time: %.4f ms\n", cpu_execution_time + simulated_delay_ms);
    printf("---------------------------------------------------------\n");
    printf(" [HMM Metrics] Total STM -> LTM Promotions : %d\n", total_stm_to_ltm_promotions);
    printf(" [HMM Metrics] Total NUR Periodic Erasures : %d\n", total_nur_bit_resets);
    printf("=========================================================\n");

    cleanup(&stm_pool, &ltm_pool);
    return 0;
}
