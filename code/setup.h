//
/*
 * Menu
 *Return to Menu
 *Add lights --> enque with random function
 *display lights
* add user input --> enque user input
*
 *
 * */




// Created by RAZER on 3/26/2025.
//

#ifndef SETUP_H
#define SETUP_H


// include the library code:

#include <LiquidCrystal.h>
#include "queue.h"

#define EXIT_OK      0
#define EXIT_ERROR  -1

typedef enum {right, left, up, down, select, none} Button;
typedef enum {rightLight, leftLight, topLight, bottomLight } Light;

///////////////////////////////FUNCTION PROTOTYPES//////////////////////////////
LiquidCrystal* InitLCD( int pin_rs, int pin_en, int pin_d4, int pin_d5,
                        int pin_d6, int pin_d7, int lcd_width, int lcd_height);

// checks button input
Button ButtonCheck();

// Creates a menu for the lcd
// Returns selected menu option - 1: enqueue 2: display queue 3: dequeue
int Menu(LiquidCrystal *lcd);

// Return to menu prompt
void ReturnToMenu(LiquidCrystal *lcd);

// Enqueue LCD Interface
void EnqueueInterface(LiquidCrystal *lcd, pQueue queue_array[]);

// Dequeue LCD Interface
int DequeueInterface(LiquidCrystal *lcd, pQueue queue_array[]);


// Logic to print one item
// Pass reference of which node to be printed
void PrintItem(LiquidCrystal *lcd, pStampedItem item);
void Print(LiquidCrystal *lcd, pQueue queue_array[]);


#endif //SETUP_H
