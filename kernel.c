#include "idt.h"
#include "video.h"
#include "keybord.h"
#include "timer.h"
#include "pmm.h"


void panic(const char *msg) {
    clear_screen();
    print("PANIC: ");
    print(msg);
    print("\nSystem halted.");
    while (1) { asm volatile ("cli; hlt"); }
}

#define ASSERT(x) \
    if (!(x)) panic("assert failed: " #x)

void kmain(void){
    clear_screen();
    print("Booting MyOS\n");
    print("Hello from C \n");       
    idt_init();     
    print("[OK] IDT\n");
    keybord_init();
    print("[OK] Keyboard\n");
pmm_init();
print("[OK] PMM initialized\n");

void *page = pmm_alloc_page();
print("[OK] Page allocated at ");
print_hex((unsigned int)page);
print("\n");


pmm_free_page(page);
print("[OK] Page freed\n");

    asm volatile ("sti");
    print("[OK] Interrupts enabled\n");
  
        


        print("NO EXCEPTION\n");
        while (1) { }    
}






