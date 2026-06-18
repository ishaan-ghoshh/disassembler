/************************************************************************/
/* File Name : lc4.c 													*/
/* Purpose   : This file contains the main() for this project			*/
/*             main() will call the loader and disassembler functions	*/
/*             															*/
/* Author(s) : tjf and you												*/
/************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lc4_memory.h"
#include "lc4_hash.h"
#include "lc4_loader.h"
#include "lc4_disassembler.h"

/* hashing function */
int hash_function(void* table, void* key) {

  unsigned short int address = *((unsigned short int*) key);

  //bucket 0: user program memory
  if (address <= 0x1FFF) {
    return 0; 
  } else if (address <= 0x7FFF) { //bucket 1: user data memory
    return 1;
  } else if (address <= 0x9FFF) { //bucket 2: OS program memory
    return 2;
  } else { //bucket 3: OS data memory
    return 3;
  }
}

/* helper to check for the correct extension */
int extension(char* file_name, char* ext) {
  //offset to the move to pointer from name to the extension
  int offset = strlen(file_name) - strlen(ext);
  //check if the extensions are equal 
  return strcmp(ext, file_name + offset);
}

/* program to mimic pennsim loader and disassemble object files */

int main (int argc, char** argv) {

	/**
	 * main() holds the hashtable &
	 * only calls functions in other files
	 */
  
  /* check if command line argument format is valid; otherwise return -1 for failure */
  if (argc < 3) {
    printf("error1: usage: ./lc4 <output_file.txt> <object_file.obj>\n");
    return 1;
  }

  //check if first file input has .txt extension
  if (extension(argv[1], ".txt") != 0) {
    printf("error1: usage: ./lc4 <output_file.txt> <object_file.obj>\n");
    return 1;
  }

  //check if rest of the file inputs have .obj extension
  for (int i = 2; i < argc; i++) {
    if (extension(argv[i], ".obj" ) != 0) {
      printf("error1: usage: ./lc4 <output_file.txt> <object_file.obj>\n");
      return 1;
    }
  }

	/* step 1: create a pointer to the hashtable: memory 	*/
	lc4_memory_segmented* memory = NULL;

	/* step 2: call create_hash_table() and create 4 buckets 	*/
  memory = create_hash_table(4, hash_function);

	/* step 3: determine filename, then open it		*/
  FILE* output_file = fopen(argv[1], "w");

  //read and parse each file
  for (int i = 2; i < argc; i++) {
    //extract filename from argv, pass it to open_file() 
    FILE* obj_file = open_file(argv[i]);
    
    //if obj file failed to open, close file, delete table, and return 1
    if (obj_file == NULL) { 
      printf("error1: failed to open %s\n", argv[i]);
      fclose(output_file);
      delete_table(memory);
      return 1;
    }

    // step 4: call function: parse_file() in lc4_loader.c & error check
    if (parse_file(obj_file, memory)!= 0) {
      printf("error1: failed to parse %s\n", argv[i]);
      fclose(obj_file);
      fclose(output_file);
      delete_table(memory);
      return 1;
    }
    

    //if closing of ouput file fails, free memory and return 2 
    if (fclose(obj_file) != 0) {
      fclose(output_file);
      delete_table(memory);
      printf("error2: failed to close %s\n", argv[i]);
      return 2;
    }
  }

	/* step 6: call function: reverse_assemble() in lc4_disassembler.c & check for errors */
  if (reverse_assemble(memory) != 0) {
    fclose(output_file);
    delete_table(memory);
    printf("error1: failed to reverse assemble memory\n");
    return 1;
  }


	/* step 7: call function: print out the hashtable to output file */
  print_table(memory, output_file);
  
  //close output file and error check
  if (fclose(output_file) != 0) {
    printf("error2: failed to close file %s\n", argv[1]);
    delete_table(memory);
    return 2;
  }

	/* step 8: call function: delete_table() in lc4_hash.c */
  delete_table(memory);

	/* only return 0 if everything works properly */
	return 0 ;
}
