//
// Created by jiricmi1 on 5/10/23.
//

#ifndef APO_PROJECT_SNAKE_H
#define APO_PROJECT_SNAKE_H
struct body_part_t;
struct snake_t;
struct body_part_t* malloc_body();
struct snake_t* malloc_snake();
void move_snake(struct snake_t* snake, const unsigned int x, const unsigned int y);
void add_body_part(struct snake_t* snake, const unsigned int x, const unsigned int y);
void remove_body_part(struct snake_t* snake);
struct snake_t* create_snake_first();

#endif //APO_PROJECT_SNAKE_H
