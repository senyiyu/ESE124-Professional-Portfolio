/* Stack ADT.
 * TODO: pick a representation (array or linked list), explain the choice in
 * README.md, and implement every function in include/stack.h.
 * Rules: no library containers. tests/test_stack.c must pass (`make test`),
 * including when you push more than `capacity` items. */
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

//The funcion below shows the definationn of  the stack stucture
struct Stack {
      /* TODO: replace with your fields */
    Cell *data;        //Array to store cells
    int capacity;      //current array capacity
    int top;           //Index of the top element

};

//Create a new stack
Stack *stack_create(int capacity)
{
   
    
    if (capacity <=0){
        return NULL;
    }

    
    Stack *s= malloc(sizeof(Stack));
    
  
    if (s == NULL){
        return NULL;
    }
   
    s->data = malloc(capacity * sizeof (Cell));

  
    if(s->data == NULL){
        free(s);
        return NULL;
    }

    //Intialize the stack
    s->capacity = capacity;
    s->top= -1;

    return s;
    
}

void stack_destroy(Stack *s)
{
             /* TODO: free everything; must accept NULL */
    //Check if the stack exists
    if(s==NULL){ 
        return;
    }

    free(s->data); //free the memory for array
    free(s);       //free the memory for stack
}

int stack_push(Stack *s, Cell c)
{
    //Check if the stack is full
    if(s->top == s->capacity - 1){

        //Double the capacity
        int new_capacity = s->capacity * 2;

       
        Cell *new_data = realloc(s->data, new_capacity * sizeof(Cell));

     
        if(new_data == NULL){
            return -1;
        }

       
        s->data = new_data;
        s->capacity = new_capacity;
    }

    //Move top up and store the new cell
    s->top++;
    s->data[s->top] = c;

    return 0;
}

int stack_pop(Stack *s, Cell *out)
{
           /* TODO: leave *out untouched when the stack is empty*/
    //check if thhe stack is empty
    if(stack_is_empty(s)){
        return -1;
    }
    //copy the top cell to out
    *out = s->data[s->top];

    //remove the top cell
    s->top--;

    return 0;
}

int stack_peek(const Stack *s, Cell *out)
{
             /* TODO: like pop, but does not remove */
    //check if the stack is empty
    if(stack_is_empty(s)){
        return -1;
    }
    //copy the top cell to out
    *out = s->data[s->top];

    return 0;

}

int stack_is_empty(const Stack *s)
{
    return s->top == -1;  //when top = -1, the stack is empty. When top = else, the stack is not empty
        //if s->top==-1, return 1, else return 0
}

int stack_size(const Stack *s)
{
     return s->top+1;        //stack size = top +1     return to the function
}

void stack_print(const Stack *s)
{
    
    /* TODO: TOP to bottom on one line, exactly like:  [3, 4], [1, 2]
     * then a newline. An empty stack prints:  (empty)                   */
    //print empty if there are no cells
    if(stack_is_empty(s)){
     printf("(empty)\n");
     return;
    }

   
    for(int i = s->top; i>=0; i--){
        printf("[%d, %d]", s->data[i].row, s->data[i].col);
        if(i>0){
            printf(", ");
        }
    }
     printf("\n");


}
