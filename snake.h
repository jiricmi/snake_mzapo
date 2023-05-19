//
// Created by jiricmi1 on 5/10/23.
//
#ifndef APO_PROJECT_SNAKE_H
#define APO_PROJECT_SNAKE_H
#include <stdlib.h>
struct body_part_t {
    struct body_part_t* next;
    struct body_part_t* previous;
    unsigned int x;
    unsigned int y;
};
struct snake_t{
    unsigned short int color;
    size_t size;
    unsigned short int direction;
    struct body_part_t* head;
    struct body_part_t* tail;
};
struct body_part_t* malloc_body();
struct snake_t* malloc_snake();
int move_snake(struct snake_t* snake, const unsigned int x, const unsigned int y);
void add_body_part(struct snake_t* snake, const unsigned int x, const unsigned int y);
int remove_body_part(struct snake_t* snake);
struct snake_t* create_snake(const unsigned short int color);
void remove_snake(struct snake_t* snake);
void direction_func(unsigned int* x, unsigned int* y, unsigned int direction);
#endif //APO_PROJECT_SNAKE_H