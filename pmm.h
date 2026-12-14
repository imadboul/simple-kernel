#ifndef PMM_H
#define PMM_H

void pmm_init(void);
void *pmm_alloc_page(void);
void pmm_free_page(void *page);
void pmm_stats(unsigned int *used, unsigned int *free);

#endif