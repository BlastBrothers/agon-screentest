/*
Example of:
  1) drawing primitive graphics
*/

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <agon/vdp.h>
#include "main.h"

uint8_t screen_mode = 8;
uint8_t mode_index = 0;

int main(void)
{
	// init
	vdp_cursor_enable(true);
	vdp_mode(screen_mode);
	vdp_set_pixel_coordinates();

	vdp_cursor_enable(true);

	//central loop
	while (true) {
		mode_index = prompt_for_mode_index();
		if (mode_index == 255) return 0;
		screen_mode = mode_index_to_screen_mode(mode_index);
		vdp_mode(screen_mode);

		//set up color palette (black, white, red, green)
		vdp_define_colour(0, 255, 0b00000000, 0b00000000, 0b00000000);
		vdp_define_colour(1, 255, 0b11000000, 0b11000000, 0b11000000);
		vdp_define_colour(2, 255, 0b11000000, 0b00000000, 0b00000000);
		vdp_define_colour(3, 255, 0b00000000, 0b11000000, 0b00000000);

		//figure out the dimensions of the squares, taking into account aspect ratio so they stay square on a 4:3 monitor
		uint16_t squarewidth;
		uint16_t squareheight;
		switch (mode_index) {
			case 1: //320x200
				squarewidth = 32;
				squareheight = 25;
				break;
			case 2: //320x240
				squarewidth = 20;
				squareheight = 20;
				break;
			case 4: //640x240
				squarewidth = 32;
				squareheight = 16;
				break;
			case 5: //640x256
				squarewidth = 32;
				squareheight = 16;
				break;
			case 7: //640x512
				squarewidth = 32;
				squareheight = 32;
				break;
			case 8: //800x600
				squarewidth = 24;
				squareheight = 24;
				break;
			default:
				squarewidth = 32;
				squareheight = 32;
		}

		vdp_get_scr_dims(true);
		uint16_t scrWidth = getsysvar_scrwidth();
		uint16_t scrHeight = getsysvar_scrheight();

		uint16_t square_numcols = scrWidth / squarewidth;
		uint16_t square_numrows = scrHeight / squareheight;		

		uint16_t box_x = 0;
		uint16_t box_y = 0;
		for (uint16_t i = 0; i < square_numrows; i++) {
			for (uint16_t j = 0; j < square_numcols; j++) {
				if (i == 0 || i == square_numrows - 1 || j == 0 || j == square_numcols - 1) {
					vdp_set_graphics_fg_colour(0, 2); //red
				} else {
					vdp_set_graphics_fg_colour(0, 1); //white
				}
				vdp_rectangle(box_x, box_y, box_x + squarewidth - 1, box_y + squareheight - 1);
				box_x += squarewidth;
			}
			box_x = 0;
			box_y += squareheight;
		}

		vdp_set_graphics_fg_colour(0, 3); //green
		vdp_rectangle(0, 0, scrWidth - 1, scrHeight - 1);

		vdp_set_text_colour(1); //white
		vdp_cursor_tab(2, 2);
		printf("%dx%d, %dx%d grid", scrWidth, scrHeight, squarewidth, squareheight);

		vdp_cursor_tab(2, 3);
		printf("Space: change");

		vdp_cursor_tab(2, 4);
		printf("Esc: exit\n");

		vdp_cursor_enable(false);

		while (true)
		{
		if (vdp_getKeyCode() == 27) //Esc
			return 0;
		if (vdp_getKeyCode() == 32) //space
			//todo
			break;
		}
	}

	return 0;
}

int8_t prompt_for_mode_index()
{
	vdp_cursor_enable(true);
	printf("Select a resolution:\n\n");
	printf("  1:  320x200 70hz (modes 12/13/14/15)\n");
	printf("  2:  320x240 60hz (modes 8/9/10/11)\n");
	printf("  3:  512x384 60hz (modes 20/21/22/23)\n");
	printf("  4:  640x240 60hz (modes 3/4/5/6)\n");
	printf("  5:  640x256 60hz (modes 27/28/29/30)\n");
	printf("  6:  640x480 60hz (modes 0/1/2)\n");
	printf("  7:  640x512 60hz (modes 24/25/26)\n");
	printf("  8:  800x600 60hz (modes 16/17)\n");
	printf("  9: 1024x768 60hz (modes 18/19)\n");
	printf("  \n");

	char c;

	while (true) {
		c = inchar();

		if (c == 27) {//Esc
			return 255;
		}

		c -= 48; //ascii number to int

		if (c > 0 && c <= 9) {
			return c;
		}
	}
	
}

int8_t mode_index_to_screen_mode(int8_t index) {
	switch (index) { //this could've been an index into an array of modes. Whatever
		case 1:
			return 12;
		case 2:
			return 8;
		case 3:
			return 20;
		case 4:
			return 3;
		case 5:
			return 27;
		case 6:
			return 0;
		case 7:
			return 24;
		case 8:
			return 16;
		case 9:
			return 19;
		default:
			return 8;
	};
}
