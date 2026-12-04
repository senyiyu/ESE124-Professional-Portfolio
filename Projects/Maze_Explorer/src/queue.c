/* Queue ADT.
 * TODO: pick a representation (circular array or linked list), explain the
 * choice in README.md, and implement every function in include/queue.h.
 * Rules: no library containers. The tests in tests/test_queue.c must pass
 * (run `make test`), including when you enqueue more than `capacity` items. */
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

struct Queue {
     Cell *data;  //Array to store cells
     int capacity; //Current array capacity
     int front;    //Index of the first cell
     int rear;    // index of the next insertion
     int size;    //Number of cells in the queue
};

Queue *queue_create(int capacity)
{
       //Check if the capacity is valid
       if(capacity <= 0){
        return NULL;
       }

       //Allocate memory for the queue
       Queue *q=malloc(sizeof(Queue));

       if(q==NULL){
        return NULL;
       }

       //Allocate memory for the cell arry
       q->data = malloc(capacity* sizeof(Cell));

       //check if memory allocation failed
       if (q->data ==NULL){
        free(q);
        return NULL;
       }

       //Intialize the queue
       q->capacity = capacity; //the capacity from function sends to the capacity fromqueue struct
       q->front = 0;
       q->rear = 0;
       q->size = 0;

       return q;


}

void queue_destroy(Queue *q)
{
              /* TODO: free everything; must accept NULL */
  
    if(q==NULL){
        return;
    }

   
    free(q->data);
    free(q);
}

int queue_enqueue(Queue *q, Cell c)
{
    //Increase the capacity if the queue is full
    if(q->size == q->capacity){
      int new_capacity =q->capacity *2;
      Cell *new_data =malloc(new_capacity *sizeof(Cell));

      if(new_data == NULL){
        return -1;
      }
      //copy cells in front-to-back order
      for(int i =0; i<q->size; i++){

        //Find the old array index
        int index = (q->front + i)% q->capacity; //after multiple time enqueue and dequeue, front is not always equal to 0
       

        //Copy the cell to the new array
        new_data[i]=q->data[index];
      }

      //replace the old array
      free(q->data);
      q->data =new_data;

      //update the queue information
      q->capacity = new_capacity;
      q->front = 0;
      q->rear = q->size;
    }
   //store the new cell
   q->data[q->rear]=c;

   q->rear=(q->rear+ 1)% q->capacity;

   //Increation the nummber of cells
   q->size++;
   return 0;


}

int queue_dequeue(Queue *q, Cell *out)
{
    
    /* TODO: leave *out untouched when the queue is empty */
    //check if the queue is empty
    if(queue_is_empty(q)){
        return -1;
    }

   
    *out = q->data[q->front];

  
    q->front = (q->front+1)% q->capacity;

    //Decrease the number of cells
    q->size--;

    return 0;
}

int queue_is_empty(const Queue *q)
{
    return q->size ==0  ;
}

int queue_size(const Queue *q)
{
    return q->size;         /* TODO */
}

void queue_print(const Queue *q)
{
    
    /* TODO: front to back on one line, exactly like:  [1, 2], [3, 4]
     * then a newline. An empty queue prints:  (empty)                   */
    //check iff the queue is empty
     if(queue_is_empty(q)){
     printf("(empty)\n");
     return;
    }
    // Loop through all cells in the queue
    for(int i =0; i<q->size; i++){
        //find the actual array index
        int index = (q->front+i)%q->capacity;

        //print the cell
        printf("[%d, %d]",  q->data[index].row, q->data[index].col);
        // Print a comma between cells
        if(i<q->size -1){
            printf(", ");
        }
        
    }
    printf("\n");
}
