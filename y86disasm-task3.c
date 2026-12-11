//u2674266@unimail.hud.ac.uk//
//Ayan Hassan // 
#include <stdio.h> 
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>

// Register names in Y86-64
const char *register_names[] =
{
    "%rax", "%rcx", "%rdx", "%rbx",
    "%rsp", "%rbp", "%rsi", "%rdi",
    "%r8", "%r9", "%r10", "%r11",
    "%r12", "%r13", "%r14",
    "UNKNOWN_REGISTER"     // if there is an unused register//
};

// Function declaration before main//
unsigned int loadBinFromFile( // reecieves  a string through a pointre and does not modify it // 
    const char *filename,
    unsigned char memory[],//array where the contents of the binary file will be stored //
    unsigned int memsize //tells max capacity of array // 
);

// This function reads 8 byte values from memory//
uint64_t readImmediate(unsigned char memory[], unsigned int PC)// here pc is the position in the binary array where the 8 byte value begins//
{
    uint64_t value = 0;  

    for (int i = 0; i < 8; i++) // loop runs 8 times //
    {
        value |= ((uint64_t)memory[PC + i]) << (i * 8);//here we type cast the value into a 64 bit integer and move the byte 8 places to the left//
    }                                                  //we use an ssignment operator to stroe the the shifted byte back into value //

    return value;
}

// Check whether an instruction has a valid opcode and function code
// Return its length, or 0 if it is not a recognised instruction//
unsigned int getInstructionLength(
    unsigned char memory[],
    unsigned int PC,
    unsigned int program_size)
{
    unsigned char opcode = memory[PC];// retrives the first byte containing the oppcode//

    int icode = (opcode >> 4) & 0xF;//extracts the first 4 bites //
    int fcode = opcode & 0xF;//extracts the last 4 which are alreayd at the rightmost position//

    unsigned int length = 0;//instruction lenght//

    switch (icode) // case vise check the value of icode // 
    {
        case 0x0: // halt//
        case 0x1: // nop//
        case 0x9: // ret//

            if (fcode == 0)
                length = 1;

            break;

        case 0x2: // Conditional moves//

            if (fcode <= 6)
                length = 2;

            break;

        case 0x3: // irmovq//

            if (fcode == 0)
                length = 10;

            break;

        case 0x4: // rmmovq//
        case 0x5: // mrmovq//

            if (fcode == 0)
                length = 10;

            break;

        case 0x6: // Arithmetic operations//

            if (fcode <= 3)
                length = 2;

            break;

        case 0x7: // Jump instructions//

            if (fcode <= 6)
                length = 9;

            break;

        case 0x8: // call//

            if (fcode == 0)
                length = 9;

            break;

        case 0xA: // pushq//
        case 0xB: // popq//

            if (fcode == 0)
                length = 2;

            break;

        default:

            return 0;
    }

    // Check that the complete instruction is available
    if (length == 0 || PC + length > program_size) // in case the length of the instruction is 0 or greater then memory break//
        return 0;

    // Validate register identifiers where required//
    if (length == 2)//checks if the instruction is 2 bytes long //
    {
        unsigned char regbyte = memory[PC + 1];
        //just like task 2 and task 1 we divide one byte into ra&rb containing each 4 bits//
        int rA = (regbyte >> 4) & 0xF;//obtains the first 4 bites shifts 4 places to the right//
        int rB = regbyte & 0xF;//obtains the last 4//

        if (icode == 0x2 || icode == 0x6)//check for code//
        {
            if (rA >= 15 || rB >= 15)//if either register number is 15 or higher the register is rejected //
                return 0;//the only return//
        }
        // checks for irmovq//
        if (icode == 0xA || icode == 0xB)
        {
            if (rA >= 15 || rB != 15)//this function uses ra as an unused regsietr and rb as the destination register //
                return 0;            //so the value of rb will be betwenn 0-14 while ra has to be 15//
        }
    }

    if (icode == 0x3)
    {
        unsigned char regbyte = memory[PC + 1];

        int rA = (regbyte >> 4) & 0xF;
        int rB = regbyte & 0xF;

        if (rA != 15 || rB >= 15)//same thing but in revrese//
            return 0;
    }
    //validating memory instaruction registers //
    if (icode == 0x4 || icode == 0x5)
    {
        unsigned char regbyte = memory[PC + 1];

        int rA = (regbyte >> 4) & 0xF;
        int rB = regbyte & 0xF;
                                   //ra identifies the register containing/reecieving the value//
        if (rA >= 15 || rB >= 15) // rb indentifies the bas eregister used to calculate the memory adress//
            return 0;             //
    }

    return length; // if all check pass the function retunrs the instruction  length // 
}

int main(int argc, char **argv) // the main function,argc calculates how many arguments,argv stores them as strings//
{
    unsigned int MAX_MEMSIZE = 4096; // max memory of the araay below//

    unsigned char memory[MAX_MEMSIZE];

    unsigned int PC = 0;//cretae the program counter ans set it to 0//

    if (argc < 2) // if less thna 2 arguments are passed//means the user has not givne a file yet //
    {
        printf("Usage: please specify a y86 binary program file in the argument.\n");
        return -1;
    }

    // Load binary program into memory
    unsigned int program_size =
        loadBinFromFile(argv[1], memory, MAX_MEMSIZE);//call the fucntion form before//load the binary form memory and pass the argument//

    if (program_size == 0)// if the orogram has no bytes to process//
    {
        return 0;
    }

    // Disassemble instructions until an invalid instruction is encountered//
    while (PC < program_size)
    {
        unsigned int startPC = PC;// to know the next instruction and also the current instruction we store our pc in a variable//

        unsigned char opcode = memory[PC];//reads the oppcode byte//

        int icode = (opcode >> 4) & 0xF;
        int fcode = opcode & 0xF;

        int rA = 0; //two variables to hold register identifiers //
        int rB = 0;

        uint64_t immediate = 0;  // 64bit variables for immeidate values and the displacement // 
        int64_t displacement = 0; // displacemnet is an offset number used with a base regsiter to find a memeory adress//

        unsigned int instruction_length =
            getInstructionLength(memory, PC, program_size); //calling the earlier function//

        // Stop when an invalid instruction or data section is encountered//
        if (instruction_length == 0) //if the instruction length is 0 menas that the instruction was not recocnised //
        {
            break;
        }

        // Decode instruction case vise.//
        switch (icode)
        {
            // Halt
            case 0x0:

                printf("halt\n");

                break;

            // Nop
            case 0x1:

                printf("nop\n");

                break;

            // Register-to-register and conditional moves//
            case 0x2:

                rA = (memory[PC + 1] >> 4) & 0xF; // the program reads the second byte of the instrcution containing the regsiters //
                rB = memory[PC + 1] & 0xF;         // it then stores them is ra and rb dividing it into 4 bits ecah//

                switch (fcode)  //gets the instrcution//
                {
                    case 0:
                        printf("rrmovq %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;
                    // here we only change the instruction name , we dont need seperate decoding logic as they follow the same register format//
                    case 1:
                        printf("cmovle %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;

                    case 2:
                        printf("cmovl %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;

                    case 3:
                        printf("cmove %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;

                    case 4:
                        printf("cmovne %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;

                    case 5:
                        printf("cmovge %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;

                    case 6:
                        printf("cmovg %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;
                }

                break;

            // Immediate-to-register move//
            case 0x3:

                rA = (memory[PC + 1] >> 4) & 0xF; //extracts regsiters form the second byte// 
                rB = memory[PC + 1] & 0xF;

                immediate = readImmediate(memory, PC + 2);//call this function to combine that imidiate value to a 64 bit integer//
                                                          // we do plus 2 as immidiate vlaues start two positions from the start of the instrcution //
                printf("irmovq $%" PRId64 ", %s\n",//prid64 here is a format macros placeholder to make sure it remains long long //
                       (int64_t)immediate,
                       register_names[rB]);

                break;

            // Register-to-memory move
            case 0x4:

                rA = (memory[PC + 1] >> 4) & 0xF;
                rB = memory[PC + 1] & 0xF;

                displacement =
                    (int64_t)readImmediate(memory, PC + 2); //get the displacement and type cast it as a 64 bit integer//

                printf("rmmovq %s, %" PRId64 "(%s)\n",
                       register_names[rA],
                       displacement,
                       register_names[rB]);

                break;

            // Memory-to-register move
            case 0x5:

                rA = (memory[PC + 1] >> 4) & 0xF;//reads the value from the fisplacement and stroes it in ra//
                rB = memory[PC + 1] & 0xF;

                displacement =
                    (int64_t)readImmediate(memory, PC + 2);

                printf("mrmovq %" PRId64 "(%s), %s\n",
                       displacement,
                       register_names[rB],
                       register_names[rA]);

                break;

            // Arithmetic operations
            case 0x6:

                rA = (memory[PC + 1] >> 4) & 0xF; //extracting registers//
                rB = memory[PC + 1] & 0xF;

                switch (fcode)//identifying the operations//
                {
                    case 0:
                        printf("addq %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;

                    case 1:
                        printf("subq %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;

                    case 2:
                        printf("andq %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;

                    case 3:
                        printf("xorq %s, %s\n",
                               register_names[rA],
                               register_names[rB]);
                        break;
                }

                break;

            // Jump instructions//
            case 0x7:

                immediate = readImmediate(memory, PC + 1); // reads the 8 byte destination address//
                                                           // only 1 as jmp function have a different format 0 is the opp code //
                switch (fcode)
                {
                    case 0:
                        printf("jmp %" PRIu64 "\n", immediate);
                        break;

                    case 1:
                        printf("jle %" PRIu64 "\n", immediate);
                        break;

                    case 2:
                        printf("jl %" PRIu64 "\n", immediate);
                        break;

                    case 3:
                        printf("je %" PRIu64 "\n", immediate);
                        break;

                    case 4:
                        printf("jne %" PRIu64 "\n", immediate);
                        break;

                    case 5:
                        printf("jge %" PRIu64 "\n", immediate);
                        break;

                    case 6:
                        printf("jg %" PRIu64 "\n", immediate);
                        break;
                }

                break;

            // Call//
            case 0x8:

                immediate = readImmediate(memory, PC + 1);//reads the destination address//

                printf("call %" PRIu64 "\n", immediate);// this prints the call instruction and its destination//

                break;

            // Return
            case 0x9:

                printf("ret\n");

                break;

            // Push//
            case 0xA:

                rA = (memory[PC + 1] >> 4) & 0xF;// here we only extarct one regsiter as the second register is unused in push//

                printf("pushq %s\n", register_names[rA]);

                break;

            // Pop//
            case 0xB:

                rA = (memory[PC + 1] >> 4) & 0xF;// same thing // 

                printf("popq %s\n", register_names[rA]);

                break;
        }

        // Move PC to the next instruction//
        PC = startPC + instruction_length;// we dont just increment the pc by 1 everytime as different instructions have differet lengts //
    }

    return 0;
}


/****************************************************************************
N.B. You do not need to modify or work in this function.

Description:
This function reads in a Y86 machine bytecode from file
and stores it in an unsigned char array.
****************************************************************************/

//note for reader // 

// Hey .This was the given code .I have not modified it just understood it and made some comments .//

unsigned int loadBinFromFile(    // loading the binary file //
    const char *filename,     
    unsigned char memory[],
    unsigned int memsize)
{
    unsigned int bytes_read = 0; //initialising bytes read to 0//

    unsigned int file_size = 0; //same thing with files here // 

    FILE *pfile = fopen(filename, "rb"); //opens the binary file//

    if (!pfile)// if the file pointer is null the file wasnt uploaded // 
    {
        printf("Unable to load file %s, please check if the path and name are correct.\n",
               filename);

        return 0;
    }

    fseek(pfile, 0, SEEK_END);//moves the file position at the end of the file // 

    file_size = ftell(pfile); // tells the current position in the file // 

    rewind(pfile);// moves it back to the begining as we want to read it from the start // 

    if (file_size > memsize) //incase the file is too long // 
    {
        printf("Program size exceeds memory size of %u.\n", memsize);
        fclose(pfile);                                             
        return 0;
    }

    bytes_read = fread(memory, 1, file_size, pfile);// read the binary from the file , pfile tells which file , 1 means 1 byte at a time //
                                                    //file size tells us how many bytes to read and memory is where it is stored //
    if (bytes_read != file_size)  // if more bytes were read than it existed // 
    {
        printf("Bytes read does not match the file size.\n");
        fclose(pfile);//close the file // 
        return 0;
    }

    fclose(pfile);

    return bytes_read;
}