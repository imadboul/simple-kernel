
#include "pmm.h"

#define page_size 4096
#define total_memory (16 * 1024 * 1024)
#define total_pages (total_memory / page_size)
#define bitmap_byte (total_pages / 8)

static unsigned char bitmap[bitmap_byte];

static void bitmap_set(int page){
    bitmap[ page / 8] |= (1 << (page % 8));
}
static void bitmap_free(int page){
    bitmap[ page / 8] &= ~(1 << (page % 8));
}

static int bitmap_test(int page){
    return bitmap[ page / 8] & (1 << (page % 8));
}


void pmm_init(void){
    for(int i = 0 ; i < bitmap_byte ;i++){
        bitmap[i] = 0;
    }
    for (int i = 0 ; i < 256 ;i++){
        bitmap_set(i);
    }
}

void *pmm_alloc_page(void) {
    for (int i = 0; i < total_pages; i++) {
        if (!bitmap_test(i)) {
            bitmap_set(i);
            return (void *)(i * page_size);
        }
    }
    return 0;   // out of memory
}

void pmm_free_page(void *page) {
    unsigned int addr = (unsigned int)page;
    if (addr % page_size != 0) return;   // not page-aligned
    int index = addr / page_size;
    bitmap_free(index);
}

void pmm_stats(unsigned int *used, unsigned int *free) {
    unsigned int u = 0;
    for (int i = 0; i < total_pages; i++) {
        if (bitmap_test(i)) u++;
    }
    *used = u;
    *free = total_pages - u;
}