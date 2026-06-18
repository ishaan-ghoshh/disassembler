/************************************************************************/
/* File Name : lc4_memory.c		 										*/
/* Purpose   : This file implements the linked_list helper functions	*/
/* 			   to manage the LC4 memory									*/
/*             															*/
/* Author(s) : tjf and you												*/
/************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "lc4_memory.h"


/*
 * adds a new node to linked list pointed to by head
 */
int add_to_list (row_of_memory** head,
		 		 unsigned short int address,
		 		 unsigned short int contents)
{

	// allocate memory for a single node
  row_of_memory* mem = malloc(sizeof(row_of_memory));

  //if malloc fails, return -1
  if (mem == NULL) {
    return -1;
  }

	//populate fields in newly allocated node with arguments: address/contents 
  mem->address = address;
  mem->contents = contents; 

  //set other fields in structure to NULL
  mem->label = NULL;
  mem->assembly = NULL;
  mem->next = NULL;

  //initialize pointers 
	row_of_memory* curr = *head;
  row_of_memory* prev = NULL;

  //find pointer to where node will be inserted 
  while (curr != NULL && curr->address < address) {
    prev = curr; 
    curr = curr->next;
  }
  
  //if head==NULL or if the address < head address, node created is the new head of the list
  if (prev == NULL) {
    mem->next = *head; 
    *head = mem;
  } else { //otherwise, insert the node into the linked list keeping it in order of ascending addresses 
    mem->next = curr; 
    prev->next = mem; 
  }

	// return 0 for success
	return 0;
}


/*
 * search linked list by address field, returns node if found
 */
row_of_memory* search_address (row_of_memory* head,
			        		   unsigned short int address )
{
  //save pointer to head 
  row_of_memory* curr = head; 
  
	// traverse linked list, searching each node for "address" 
  while (curr != NULL && curr->address <= address) {
    if (curr->address == address) { //return pointer to node in the list if item is found 

      return curr; 
    }
    curr = curr->next; 
  }

	// return NULL if list is empty or if "address" isn't found 
	return NULL;
}

/*
 * search linked list by opcode field, returns node if found
 */
row_of_memory* search_opcode (row_of_memory* head,
				      		  unsigned short int opcode  )
{

  //save pointer to head 
  row_of_memory* curr = head; 

	//traverse linked list until node is found with matching opcode AND "assembly" field of node is empty
  while (curr != NULL) {
    if (((curr->contents) >> 12) == opcode && curr->assembly == NULL) { // return pointer to node in the list if item is found 
      return curr; 
    }
    curr = curr->next; 
  }
  
	//return NULL if list is empty or if no matching nodes 
	return NULL ;
}

/*
 * delete the node from the linked list with matching address
 */
int delete_from_list (row_of_memory** head,
			          unsigned short int address ) 
{
	//if head is NULL, return -1
  if (*head == NULL) {
    return -1;
  }

  //initialize pointers 
  row_of_memory* curr = *head;
  row_of_memory* prev = NULL;

  //move the curr pointer to the node that needs to be deleted (if found)
  while (curr != NULL && curr->address != address) {
    prev = curr; 
    curr = curr->next;
  }

  //no matching address found
  if (curr == NULL) {
    return -1;
  }

  //in the case we're deleting the head, update the head pointer
  if (prev == NULL) {
    *head = curr->next; 
  } else { //deleting any other node
    prev->next = curr->next; 
  }
  
  //free the memory space reserved for the deleted node 
  free(curr->label);
  free(curr->assembly);
  free(curr);

  return 0; 
}

void print_list (row_of_memory* head, 
				 FILE* output_file )
{
	// make sure head isn't NULL
  if (head == NULL) {
    return;
  }

  //otherwise set pointer to head
  row_of_memory* curr = head; 

  //traverse linked list, print information in each node to output_file 
  while (curr != NULL) {
    fprintf(output_file, "%-20s %-20.4X %-20.4X %-20s\n",
      curr->label == NULL ? "" : curr->label, 
      curr->address, 
      curr->contents, 
      curr->assembly == NULL ? "" : curr->assembly);
      
    curr = curr->next;
  }

	return;
}

/*
 * delete entire linked list
 */
void delete_list (row_of_memory** head)
{
  //return immediately on null head
  if (*head == NULL) {
    return; 
  }

  //save pointer to head 
  row_of_memory* curr  = *head; 

	//traverse through list and delete entire list node by node
  while (curr != NULL) {
    row_of_memory* next = curr->next; 

    //free memory for the current node
    free(curr->label);
    free(curr->assembly);
    free(curr);

    //set current pointer to next node
    curr = next; 
  }

	// set head = NULL upon deletion 
  *head = NULL;

	return;
}