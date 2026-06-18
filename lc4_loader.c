    /************************************************************************/
/* File Name : lc4_loader.c		 										*/
/* Purpose   : This file implements the loader (ld) from PennSim		*/
/*             It will be called by main()								*/
/*             															*/
/* Author(s) : tjf and you												*/
/************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "lc4_memory.h"
#include "lc4_hash.h"

/* declarations of functions that must defined in lc4_loader.c */

FILE* open_file(char* file_name)
{
  //if pointer passed in is NULL, return NULL
	if (file_name == NULL) {
    return NULL;
  }

  //open file (rb for reading binary files)
  FILE* file = fopen(file_name, "rb");

  //failed to open, return NULL
  if (file == NULL) {
    return NULL;
  }

  //otherwise return file pointer 
  return file;
}

int parse_file (FILE* my_obj_file, lc4_memory_segmented* memory)
{
  //input validity check
  if (my_obj_file == NULL || memory == NULL) {
    return -1;
  }

  unsigned char word[2];  

  //while loop to traverse through each word in file 
  while (fread(&word, sizeof(unsigned char), 2, my_obj_file) == 2) {
  
    //header is first word of obj file 
    unsigned short int header = (word[0] << 8) | word[1];
    
    //read next word; if error, return -1
    if (fread(&word, sizeof(unsigned char), 2, my_obj_file) != 2) {
      return -1;
    }

    //start address is second word of obj file 
    unsigned short int address = (word[0] << 8) | word[1];

    //read next word; if error, return -1
    if (fread(&word, sizeof(unsigned char), 2, my_obj_file) != 2) {
      return -1;
    }

    //<n> is third word of obj file 
    unsigned short int n = (word[0] << 8) | word[1];

    if (header == 0xCADE || header == 0xDADA) { //header type corresponds to CODE/DATA
      for (int i = 0; i < n; i++) {
        //read each word; if fails, returns error 
        if (fread(&word, sizeof(unsigned char), 2, my_obj_file) != 2) {
          return -1;
        }

        //16-bit value at the current word 
        unsigned short int val = (word[0] << 8) | word[1];

        //save curr row of memory to mem by searching in hash table
        row_of_memory* mem = search_tbl_by_address(memory, address + i);

        //if does not exist, add memory row at address = address + i in the hash table; if fails, return -1 for erro
        if (mem == NULL) {
          if (add_entry_to_tbl(memory, address + i, val) != 0) {
            return -1;
          }
        } else {
            mem->contents = val;
          }
        }
    } else if (header == 0xC3B7) { //header corresponding to SYMBOL
      //allocate bytes for label string & null terminator
      char* label = malloc(n + 1);

      //return error if malloc failed 
      if (label == NULL) {
        return -1;
      }
    
      //read n characters into label; in the case it fails, free memory space for label and return -1 for error
      if (fread(label, sizeof(char), n, my_obj_file) != n) {
        free(label);
        return -1;
      }

      //add string terminating sequence to end of label
      label[n] = '\0';

      //search hash table based on address and return back node assoc. with this instruction
      row_of_memory* mem = search_tbl_by_address(memory, address);

      //if symbol doesn't already in the hash table, add it  
      if (mem == NULL) {
        if (add_entry_to_tbl(memory, address, 0) != 0) { //error check for adding it to hash table
          free(label);
          return -1;
        }
        mem = search_tbl_by_address(memory, address);  

        //error check
        if (mem == NULL) {
          free(label);
          return -1;
        }
      }

      //populate label field for this node
      mem->label = label; 
    } else { //unknown header type 
      return -1;
    }
  }

  //succesfully reached EOF
	return 0 ;
}
