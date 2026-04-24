#include "queue.h"

pQueue CreateQueue (void) {
  pQueue pnew = (pQueue)malloc(sizeof (struct queue));
  if (pnew != NULL) {
    pnew->front = NULL;
    pnew->back =  NULL;
    pnew->count = 0;
  }
  return pnew;
}

//one pos of arr for light patter, other for user input
int CreateQueueArray(pQueue queue_array[]){
  for (int i=0; i<2; i++) {
    queue_array[i] = CreateQueue();
    if (queue_array[i] == NULL) {
      //fprintf (stderr, "ERROR: Failed to create queue %d\n", i);
      Serial.print("ERROR: Failed to create queue ");
      Serial.print(i);
      Serial.println(".");
      return EXIT_ERR;
    }
  }
  return EXIT_OK;
}

// Code to create new item and initialize value field
pStampedItem CreateLightItem (int data) {
	pStampedItem pnew = (pStampedItem) malloc(sizeof(StampedItem));
	if (pnew != NULL)	{
		pnew->data = data;
    pnew->next = NULL;
	} else {
    //fprintf (stderr, "ERROR: Failed to create queue %d\n", i);
    Serial.print("ERROR: Failed to create new item ");
    Serial.println(".");
  }
	return pnew;
}

bool IsQEmpty (pQueue queue) {
  //returns True if queue is empty
  return (queue->count == 0);

}

int Enqueue (pQueue queue, pStampedItem item) {

  //if the queue is empty, the back and front of the queue will point to the same item
  if (IsQEmpty(queue)) {
    queue->front = item;
    queue->back = item;
  }
  //if its not empty
  else {
    //back's next gets updated to point to the item, back gets updated to the item,
    // and the item's next points to Null
    queue->back->next = item;
    queue->back = item;
    queue->back->next = NULL;
  }
  //increase the size of the queue by 1
  queue->count++;

  return EXIT_OK;
}

int EnqueueLights(pQueue queue, pStampedItem item) {
  Light next = rand() % 4;
  Enqueue(queue, CreateLightItem(next));
  return EXIT_OK;
}

void Display(pQueue queue) {
  item *temp = queue->front;

  while(temp->front != NULL) {
    digitalWrite(leds[temp->front->data], HIGH);
    delay(250);
    digitalWrite(leds[temp->front->data], LOW);
    temp = temp->next;
  }

}



int Compare (pQueue queueLights, pQueue queueUser) {
  //return 0 is loose, 1 is correct

  if (queueLights->count != queueUser->count) return 0;

  int count = 0;
  item *tempLights = queueLights->front;
  item *tempUser = queueUser->front;
  while (count != queueUser->count) {
    if(tempUser->data != tempLights->data) return 0;

    tempUser = tempUser->next;
    tempLights = tempLights->next;
    count++;
  }
  return 1;

}


/*
int Dequeue (pQueue queue, long &timestamp) {

  //if the queue is empty, it will return an error
  if (IsQEmpty(queue)) return EXIT_ERR;

  //check if there is only one item, which will have head and tail to null
  if (queue->front == queue->back) {
    //getting the item and pointer we want to deque
    timestamp = queue->front->timestamp;
    item *old = queue->front;
    free(old); //freeing the pointer
    //setting front and back to NUll
    queue->front = NULL;
    queue->back = NULL;
  }
  else{
    //getting the pointer and item that we want to deque
    item *old = queue->front;
    timestamp = queue->front->timestamp;
    //setting the front to the next value in the queue
    queue->front = queue->front->next;
    free(old); //freeing the pointer
    old = NULL;
  }

  //decreasing the size of the queue by 1
  queue->count--;

  return EXIT_OK;
} */

int DequeueAll (pQueue queue) {

  //if the queue is empty, return an error
  if (IsQEmpty(queue)) return EXIT_ERR;

  //temp to keep track of item removed
  item *temp = queue->front;

  //loop through until the front is Null
  while (queue->front != NULL) {

    //update front to the item behind
    queue->front = queue->front->next;
    //free the temp
    free(temp);
    //update temp to the next item
    temp = queue->front;

  }
  //set the front and back pointers to Null since nothing is in the queue
  queue->front = NULL;
  queue->back = NULL;
  free(temp); //free the temp
  //reset the count to 0
  queue->count = 0;

  return EXIT_OK;
}

