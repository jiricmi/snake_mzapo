//
// Created by jiricmi1 on 5/10/23.
//
#include "snake.h"
#include <stdlib.h>
#include <stdio.h>

struct body_part_t {
    struct body_part_t* next;
    struct body_part_t* previous;
    unsigned int x;
    unsigned int y;
};


struct snake_t{
    unsigned short int color;
    size_t size;
    struct body_part_t* head;
    struct body_part_t* tail;
};

struct body_part_t* malloc_body() {
    struct body_part_t* body = (struct body_part_t*) malloc(sizeof(struct body_part_t));
    if(body == NULL) {
        fprintf(stderr, "Cannot malloc body\n");
        exit(1);
    }
    body->next = NULL;
    body->previous = NULL;
    return body;
}

struct snake_t* malloc_snake() {
    struct snake_t* snake = (struct snake_t*) malloc(sizeof(struct snake_t));
    if(snake == NULL) {
        fprintf(stderr, "Cannot malloc snake\n");
        exit(1);
    }
    snake->tail = NULL;
    snake->head = NULL;
    snake->color = 0x07E0;
    snake->size = 0;

    return snake;
}

void move_snake(struct snake_t* snake, const unsigned int x, const unsigned int y) {
    add_body_part(snake, x, y);
    remove_body_part(snake);
}

void add_body_part(struct snake_t* snake, const unsigned int x, const unsigned int y) {
    printf("Adding body\n");
    struct body_part_t* new_head = malloc_body();
    new_head->x = x;
    new_head->y = y;
    if(snake->head == NULL) {
        snake->head = new_head;
        snake->tail = new_head;
    } else {
        struct body_part_t* head = snake->head;
        new_head->next = head;
        head->previous = new_head;
        snake->head = new_head;
    }
    snake->size += 1;
}

/*removes body part from part*/
void remove_body_part(struct snake_t* snake) {
    if(snake->tail != NULL) {
        struct body_part_t* tail = snake->tail;
        if(snake->tail == snake->head) {
            snake->head = NULL;
            snake->tail = NULL;
            free(tail);
        } else {
            struct body_part_t* new_tail = snake->tail->previous;
            new_tail->next = NULL;
            snake->tail = new_tail;
            free(tail);
        }
        snake->size -= 1;
    } else {
        fprintf(stderr, "Warning: empty snake\n");
    }
}

struct snake* create_snake_first() {
	struct snake* snake = malloc_snake();
	for(int i = 0; i < 3; i++) {
		add_body_part(snake, 8+i, 5); 
	}
	return snake;

}

void remove_snake(struct snake_t* snake) {

}
