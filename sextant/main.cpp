#include <hal/multiboot.h>
#include <drivers/Screen.h>
#include <drivers/SerialPort.h>

// TP2
#include <sextant/interruptions/idt.h>
#include <sextant/interruptions/irq.h>
#include <sextant/interruptions/exception.h>
#include <sextant/interruptions/handler/handler_tick.h>
#include <sextant/interruptions/handler/handler_keyboard.h>
#include <drivers/timer.h>
#include <drivers/Keyboard.h>
// TP3
#include <sextant/memory/memory.h>

// TP4
#include <sextant/scheduling/cpu_context.h>
#include <sextant/scheduling/preemptive/thread.h>
#include <sextant/types.h>


#include <sextant/Synchronisation/Spinlock/Spinlock.h>

#include <hal/pci.h>
#include <drivers/vga.h>
#include <drivers/BochsScreen.h>

#include <sextant/sprite.h>

#include <Applications/Esquive/Arena.h>
#include <Applications/Esquive/ThreadPlayer.h>
#include <Applications/Esquive/config.h>
#include <Applications/Esquive/ThreadBall.h>

extern char __e_kernel,__b_kernel, __b_data, __e_data,  __b_stack, __e_load ;
int i;

extern vaddr_t bootstrap_stack_bottom; //Adresse de dbut de la pile d'excution
extern size_t bootstrap_stack_size;//Taille de la pile d'excution

void demo_vga() {
	set_vga_mode13(); // set VGA mode
	set_palette_vga(palette_vga); // set to given palette

	ui16_t offset = 0;
	while(1) {
		clear_vga_screen(0); // put the color 0 on each pixel
		plot_square(offset, 50, 25, 4); // plot a square of 25 width at 50,50 of color 4
		draw_sprite(sprite_door_data, 32, 32, 100,100); // draw the 32x32 sprite at 100,100
		offset = (offset + 1) % 640;
	}
}

void demo_bochs_8() {
	ui16_t WIDTH = 640, HEIGHT = 400;
	BochsScreen<Indexed8> vga(WIDTH, HEIGHT);
	const char SPEED = 2;
	Keyboard c;

    vga.init();
    vga.clear(0);

    // only usefull in 4 or 8 bits modes
    vga.set_palette(palette_vga);
    vga.plot_palette(0, 0, 25);

	int x = 0, y = 0;

	while (true) {

		if (c.is_pressed(AZERTY::K_Z)) {
			y -= SPEED;
			if (y < 0) y += HEIGHT;
		}
		if (c.is_pressed(AZERTY::K_Q)) {
			x -= SPEED;
			if (x < 0) x += WIDTH;
		}
		if (c.is_pressed(AZERTY::K_S)) {
			y = (y + SPEED) % HEIGHT;
		}
		if (c.is_pressed(AZERTY::K_D)) {
			x = (x + SPEED) % WIDTH;
		}
		
		vga.clear(1);
		vga.plot_sprite(sprite_data, SPRITE_WIDTH, SPRITE_HEIGHT, x, y);
		vga.swapBuffer(); // call this after you finish drawing your frame to display it, it avoids screen tearing
	}
}

void demo_bochs_32() {
	BochsScreen<XRGB8888> vga(640, 400);

	vga.init();
	
	ui8_t offset = 0;
	while(true) {
		
		for (int y = 0; y < vga.getHeight(); y++) {
			for (int x = 0; x < vga.getWidth(); x++) {
				vga.paint(x, y, 
					(~x << y%3) + offset & y, 
					~offset * (x & ~y), 
					offset | (~y < 2 - x % 16));
			}
		}
		vga.swapBuffer();
		++offset;
	}
}

void demo_esquive() {
    BochsScreen<Indexed8> vga(ARENA_WIDTH, ARENA_HEIGHT);
    Keyboard keyboard;
    Arena arena;

    if (!vga.init())
        return;

    vga.set_palette(palette_vga);

    ThreadPlayer j1(&arena, &keyboard, 0,
        AZERTY::K_Z, AZERTY::K_S,
        AZERTY::K_Q, AZERTY::K_D);

    ThreadPlayer j2(&arena, &keyboard, 1,
        AZERTY::K_O, AZERTY::K_L,
        AZERTY::K_K, AZERTY::K_M);
    
    ThreadBall balle(&arena);

    j1.start();
    j2.start();
    balle.start();

    while (true) {
        arena.lock();

        int x1 = arena.getPlayer(0)->getX();
        int y1 = arena.getPlayer(0)->getY();

        int x2 = arena.getPlayer(1)->getX();
        int y2 = arena.getPlayer(1)->getY();
   
        int bx = arena.getBallX();
	int by = arena.getBallY();

	bool fini = arena.isFinished();

        arena.unlock();

        vga.clear(0);

        vga.plot_square(x1, y1, PLAYER_SIZE, 4);
        vga.plot_square(x2, y2, PLAYER_SIZE, 2);

	if (!fini)
	    vga.plot_square(bx, by, BALL_SIZE, 14);

        vga.swapBuffer();

        thread_yield();
    }
}

void demo_balle(Screen *screen) {
    SerialPort serial;
    Arena arena;
    ThreadBall balle(&arena);

    balle.start();

    int prevCol = -1;
    int prevRow = -1;

    while (true) {
        arena.lock();
        int bx = arena.getBallX();
        int by = arena.getBallY();
        bool fini = arena.isFinished();
        arena.unlock();

        int col = bx / 4;
        int row = by / 8;

        if (prevCol >= 0 && prevRow >= 0 && (prevCol != col || prevRow != row))
            screen->printChar(prevRow, prevCol, WHITE, BLACK, ' ');

        screen->printChar(row, col, YELLOW, BLACK, 'O');
        prevCol = col;
        prevRow = row;

        serial.writeString("bx=");
        serial.writeNumber(bx);
        serial.writeString(" by=");
        serial.writeNumber(by);
        serial.writeString(" fini=");
        serial.writeNumber(fini ? 1 : 0);
        serial.writeChar('\n');

        thread_yield();
    }
}

void demo_collision() {
    SerialPort serial;
    Arena arena;
    bool affiche = false;

    arena.getPlayer(0)->init(ARENA_WIDTH / 2 - PLAYER_SIZE / 2, ARENA_HEIGHT / 2 - PLAYER_SIZE / 2);

    ThreadBall balle(&arena);
    balle.start();

    while (true) {
        arena.lock();
        int bx = arena.getBallX();
        int by = arena.getBallY();
        bool fini = arena.isFinished();
        int gagnant = arena.getWinner();
        arena.unlock();

        if (!affiche) {
            serial.writeString("bx=");
            serial.writeNumber(bx);
            serial.writeString(" by=");
            serial.writeNumber(by);
            serial.writeString(" fini=");
            serial.writeNumber(fini ? 1 : 0);
            serial.writeString(" gagnant=");
            serial.writeNumber(gagnant);
            serial.writeChar('\n');
            if (fini)
                affiche = true;
        }

        thread_yield();
    }
}

extern "C" void Sextant_main(unsigned long magic, unsigned long addr){
	Screen screen;
	Timer timer;

	idt_setup();
	exception_setup();
	irq_setup();
	//Initialisation de la frequence de l'horloge

	timer.i8254_set_frequency(1000);
	irq_set_routine(IRQ_TIMER, tickTock);

	asm volatile("sti" ::: "memory");//Autorise les interruptions

	irq_set_routine(IRQ_KEYBOARD, handler_keyboard);

	multiboot_info_t* mbi;
	mbi = (multiboot_info_t*)addr;

	mem_setup(& __e_kernel,(mbi->mem_upper<<10) + (1<<20),&screen);

	screen.clearScreen(BLACK);

	thread_subsystem_setup(bootstrap_stack_bottom,bootstrap_stack_size);
	sched_subsystem_setup();

	irq_set_routine(IRQ_TIMER, sched_clk);

	// initialize pci bus to detect GPU address
	checkBus(0);


	// demo_vga();
	// demo_bochs_8();
	// demo_bochs_32();
	demo_esquive();
}
