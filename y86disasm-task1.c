//u2674266@unimail.hud.ac.uk
//Ayan Hassan// 
//task1//
#include <stdio.h> 
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
// this is the function declaration/prototype we declear the function before the main c function to make sure the compiler knows that this function exixts// 
int convertStrToByteCode(char *str, unsigned char inst[], int size); 
//this function converts hexa value to actual bytes which are then stored in inst[]//

/* Register names */ 
// we use the following strcuture to store our register names //
//the * towrads registers hows that for every value in the array points to a cahracter//
const char *registers[] = {
    "%rax", "%rcx", "%rdx", "%rbx",
    "%rsp", "%rbp", "%rsi", "%rdi",
    "%r8",  "%r9",  "%r10", "%r11",
    "%r12", "%r13", "%r14", "NONE"   // none is used when no register is needed//
};

//this function reads a 8 byte value and reconstructs the actual number// 
uint64_t readImmediate(unsigned char instruction[], int start) {

    uint64_t value = 0;//we create a 64 bit variable and set it to 0 we will slowly build our number in this variable//

    for (int i = 0; i < 8; i++) { // loop runs 8 times as there are 8 bits in a byte//
        value |= ((uint64_t)instruction[start + i]) << (i * 8); // we type cast the byte into a 64 bit integer , instruction gives us one// 
                                                                //value everytime the loop runs "<<" part indicates the left side movement of bytes//
    }                                                           // we use an assignment operator rather than an = as it combines the shifted byte//
                                                                 //with the rest of the number and assigns it to value//

    return value;
}

// calculating the byte displacement,we use unsigned as we can have both positive and negative displacements//
int64_t readDisplacement(unsigned char instruction[], int start) {
    return (int64_t)readImmediate(instruction, start);
}
//the main function// //argc tells us how many argumnes while argv stores them as strings//
int main(int argc, char **argv) {

    FILE *pFile = NULL;   // we create a pointer to the file and set it as null in the start//
    char buffer[128];  //creates an array  with 128 characters where every line read from the file is kept temporarily//
//this section determines which file to read // 
    if (argc < 2) { //if only 1 argumnet provided //
        pFile = fopen("./test1.txt", "r");//default file will opne//
    } else {
        pFile = fopen(argv[1], "r");//otherwise read whatever is given //
    }

    if (pFile == NULL) { //checking if the file has opened or not//
        printf("Error opening test file. Please check that it exists.\n");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), pFile) != NULL) { // this line reads a line from the file and the processes it . Then oves to the next//
                                                            //if we remeber we stored 128 characters in buffer we use fgets to store/read the file//
                                                            //when the file pointer becomes null it stops //
        unsigned char instruction[10] = {0};//creates an array for byte code//

        int size = convertStrToByteCode(buffer, instruction, 10); // call the prototype function //

        if (size <= 0 || size > 10) { // makes sure the right amount of bytes were converted//
            continue;
        }

        int opcode = instruction[0]; 

        
        int rA = (instruction[1] >> 4) & 0xF;// we move 4 bits to the right  and use 0xf to make sure no extra bits from the left side leak//
                                             
        int rB = instruction[1] & 0xF; //0fx wipes whats left as its already in the rightmost position//

        uint64_t immediate;   // declaring variables//
        int64_t displacement;

        switch (opcode) {  //we use a swicth statement to give answers case vise//
  
            case 0x00:
                printf("halt\n");  //stop//
                break;

            case 0x10:
                printf("nop\n");  // no operation//
                break;
            // we check every variable and give the corresponding oppcode as the answer 
            case 0x20:
                printf("rrmovq %s, %s\n",
                       registers[rA], registers[rB]); // here we print the corresponding instruction and teh registeres 
                break;

            case 0x21:
                printf("cmovle %s, %s\n",
                       registers[rA], registers[rB]); // we use a regsiter array as ra&rb contain numbers , an array makes them readable//
                break;

            case 0x22:
                printf("cmovl %s, %s\n",
                       registers[rA], registers[rB]);
                break;

            case 0x23:
                printf("cmove %s, %s\n",
                       registers[rA], registers[rB]);
                break;

            case 0x24:
                printf("cmovne %s, %s\n",
                       registers[rA], registers[rB]);
                break;

            case 0x25:
                printf("cmovge %s, %s\n",
                       registers[rA], registers[rB]);
                break;

            case 0x26:
                printf("cmovg %s, %s\n",
                       registers[rA], registers[rB]);
                break;

            case 0x30:
                immediate = readImmediate(instruction, 2);//here we call the older fucntion we start at 2 due to the byte structure indexing//
                                                          
                printf("irmovq $%" PRId64 ", %s\n",        //a formating macros is used as a placeholder for the 64 bit int type//
                       (int64_t)immediate, registers[rB]);
                break;

            case 0x40:
                displacement = readDisplacement(instruction, 2);

                printf("rmmovq %s, %" PRId64 "(%s)\n",
                       registers[rA], displacement, registers[rB]);
                break;

            case 0x50:
                displacement = readDisplacement(instruction, 2);// we call this function to reconstrcut the 8 bit statement //

                printf("mrmovq %" PRId64 "(%s), %s\n",
                       displacement, registers[rB], registers[rA]);
                break;

            case 0x60:
                printf("addq %s, %s\n",
                       registers[rA], registers[rB]);
                break;

            case 0x61:
                printf("subq %s, %s\n",
                       registers[rA], registers[rB]);
                break;

            case 0x62:
                printf("andq %s, %s\n",
                       registers[rA], registers[rB]);
                break;

            case 0x63:
                printf("xorq %s, %s\n",
                       registers[rA], registers[rB]);
                break; 
            
                
            //these cases below deal with conditional and unconditional jumps//
            case 0x70:
                immediate = readImmediate(instruction, 1);  // since its a jmp instruction we use start point as 1 //
                                                            // as jmp functions have a destination adress // 
                printf("jmp %" PRIu64 "\n", immediate);
                break;

            case 0x71:
                immediate = readImmediate(instruction, 1);
                printf("jle %" PRIu64 "\n", immediate);
                break;

            case 0x72:
                immediate = readImmediate(instruction, 1);
                printf("jl %" PRIu64 "\n", immediate);
                break;

            case 0x73:
                immediate = readImmediate(instruction, 1);
                printf("je %" PRIu64 "\n", immediate);
                break;

            case 0x74:
                immediate = readImmediate(instruction, 1);
                printf("jne %" PRIu64 "\n", immediate);
                break;

            case 0x75:
                immediate = readImmediate(instruction, 1);
                printf("jge %" PRIu64 "\n", immediate);
                break;

            case 0x76:
                immediate = readImmediate(instruction, 1);
                printf("jg %" PRIu64 "\n", immediate);
                break;

            case 0x80:
                immediate = readImmediate(instruction, 1);//the call function tranfers a procedure to a destination and has a return adrees so that the execution retruns//
                printf("call %" PRIu64 "\n", immediate);//reading the 8 bite destination of the function//
                break;

            case 0x90:
                printf("ret\n"); // it uses the retunr adress printed by the call function ans we just print ret//
                break;

            case 0xA0:
                printf("pushq %s\n", registers[rA]);//we push whats in the register assosiated with ra to the stack//
                break;

            case 0xB0:
                printf("popq %s\n", registers[rA]);
                break;

            default:
                printf("TODO: undisassembled opcode\n");    // if the oppcode does not match any of the cases above //
                break;
        }
    }

    fclose(pFile);   // close the file //

    return 0;
}
// what was already provided// 

/****************************************************************************
N.B. You do not need to modify or work in this function.

Description:
This function converts a line of machine code read from the text file
into machine byte code.
****************************************************************************/


//note for reader // 

// Hey .This was the given code .I have not modified it just understood it and made some comments .//

int convertStrToByteCode(char *str, unsigned char inst[], int size) {

    char *endstr = str;//a pointer to the start of the string //
    int byteCount = 0;//stores how many bytes were converted //

    while (*endstr != '\n' && *endstr != '\0' && *endstr != '\r') {//while endtsr is not a new line, not a null terminator and nota carrige retunr the loop will run//

        if (endstr[0] == ' ' || endstr[0] == '\t') { //skips empty spaces between bytes//
            endstr++;//move the pointer one character forward//
            continue;
        }

        if (endstr[1] == '\0' || endstr[1] == '\n' || // does the same check as in line 244 but for the line fater the current line//
            endstr[1] == '\r') {
            break;
        }

        if (byteCount >= size) {  //if we exeed the limit of the destination array //
            break;
        }

        char byteValue[3]; // new array with space for 3 characters two hexa and one null terminator//

        byteValue[0] = endstr[0];//copying the values inot the newly formed array//
        byteValue[1] = endstr[1];
        byteValue[2] = '\0';

        inst[byteCount++] = (unsigned char)strtol(byteValue, NULL, 16);//inst stores the temporaray array in the main destination array//
                                                                       //strtol is used to get a long integer with abse 16 as specified//
                                                                       // we use the current value of bytecount the increase it by 1//

        endstr += 2; // as each byte contains two hex characters the pointer moves by 2 spaces every time // 
    }

    return byteCount;
}

