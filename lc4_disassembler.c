/************************************************************************/
/* File Name : lc4_disassembler.c 										*/
/* Purpose   : This file implements the reverse assembler 				*/
/*             for LC4 assembly.  It will be called by main()			*/
/*             															*/
/* Author(s) : tjf and you												*/
/************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lc4_hash.h"

/* helper function to append char to assembly string */
void append_char(char* s, char c) {
  int i = 0; 
  
  //find the null terminating character
  while (s[i] != '\0') {
    i++;
  }

  //place the new character at the end of the string, followed by the null terminating character
  s[i] = c;
  s[i + 1] = '\0';
}

/* helper function to append int to assembly string */
void append_int(char* s, int i) {
  if (i < 0) {
    //append negative sign for negative int 
    append_char(s, '-');
    i = -i; 
  }
  
  //recursively print digits of i
  if (i >= 10) {
    append_int(s, i / 10);
  }
  append_char(s, '0' + (i % 10));
}

/* helper function to append register to assembly string */
void append_reg(char*s , int r) {
  //append R with the register number using helpers 
  append_char(s, 'R');
  append_int(s, r);
}

int reverse_assemble (lc4_memory_segmented* memory) 
{
  //if null hash table then return -1 for error  
  if (memory == NULL || memory->buckets == NULL) {
    return -1;
  }

  //we only want to disassemble user program memory & OS program memory
  for (int i = 0; i < memory->num_of_buckets; i += 2) {
    //check opcodes = 0x0001 and 0x0101
    for (int opcode = 1; opcode <= 5; opcode += 4) {
      
      //call search_opcode helper to find a row of memory with the corresponding opcode 
      row_of_memory* mem = search_opcode(memory->buckets[i], opcode);

      while (mem != NULL) {
        //store instruction from row of memory
        unsigned short int instruction = mem->contents; 

        //store register values, subopcode, etc. for instruction
        int rd = (instruction >> 9) & 0x7; 
        int rs = (instruction >> 6) & 0x7; 
        int rt = instruction & 0x7; 
        int immediate = (instruction >> 5) & 0x1; //1 for immediate instructions, 0 otherwise
        int subopcode = (instruction >> 3) & 0x7; 

        //allocate 20 characters for assembly 
        mem->assembly = malloc(20);

        //return -1 if malloc failed
        if (mem->assembly == NULL) {
          return -1;
        }

        if (opcode == 0x1) {
          if (immediate == 1) { //if ADD immediate 
            //find the immediate value
            int imm5 = instruction & 0x1F;
            
            //sign extension
            if (imm5 & 0x10) {
              imm5 = imm5 - 32; 
            }

            //format the assembly string 
            strcpy(mem->assembly, "ADD ");
            append_reg(mem->assembly, rd);
            strcat(mem->assembly, ", ");
            append_reg(mem->assembly, rs);
            strcat(mem->assembly, ", #");
            append_int(mem->assembly, imm5);

          } else { //for non-immediate instructions
            switch(subopcode) { //find the matching subopcode and concatenate to string at mem->assembly
              case 0:
                strcpy(mem->assembly, "ADD ");
                break;
              case 1: 
                strcpy(mem->assembly, "MUL ");
                break;
              case 2:
                strcpy(mem->assembly, "SUB ");
                break;
              case 3:
                strcpy(mem->assembly, "DIV ");
                break;
            }

            //format the rest of the assembly string 
            append_reg(mem->assembly, rd);
            strcat(mem->assembly, ", ");
            append_reg(mem->assembly, rs);
            strcat(mem->assembly, ", ");
            append_reg(mem->assembly, rt);
          }
        }

        if (opcode == 0x5) {
          if (immediate == 1) { //if AND immediate 
            //find the immediate value
            int imm5 = instruction & 0x1F;
            
            //sign extension
            if (imm5 & 0x10) {
              imm5 = imm5 - 32; 
            }

            //format the assembly string 
            strcpy(mem->assembly, "AND ");
            append_reg(mem->assembly, rd);
            strcat(mem->assembly, ", ");
            append_reg(mem->assembly, rs);
            strcat(mem->assembly, ", #");
            append_int(mem->assembly, imm5);

          } else { //for non-immediate instructions
            int not = 0; //value to track if the instruction is a not instruction
            switch(subopcode) { //find the matching subopcode and concatenate to string at mem->assembly
              case 0:
                strcpy(mem->assembly, "AND ");
                break;
              case 1: 
                strcpy(mem->assembly, "NOT ");
                not = 1;
                break;
              case 2:
                strcpy(mem->assembly, "OR ");
                break;
              case 3:
                strcpy(mem->assembly, "XOR ");
                break;
            }

            //format the rest of the assembly string 
            append_reg(mem->assembly, rd);
            strcat(mem->assembly, ", ");
            append_reg(mem->assembly, rs);
            if (not != 1) { //add the rt register for non-NOT instructions
            strcat(mem->assembly, ", ");
            append_reg(mem->assembly, rt);
            }
          }
        }

        //set curr mem pointer to search the next valid opcode in the bucket
        mem = search_opcode(memory->buckets[i], opcode);
      }
    }
  }
  //return 0 for success
	return 0;
}
