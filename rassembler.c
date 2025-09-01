#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OP_LDI  0x1
#define OP_ADD  0x2
#define OP_SET  0x3
#define OP_HLT  0xf

#define ERR_ILLINT 0x7f // illegal instruction
#define ERR_BADSYM 0x80 // invalid symbol (generic)

#define VALIDATE_REG_INDEX(idx) \
    if ((idx) < 0) \
    { \
        fprintf(stderr, "Invalid register found!\n"); \
        fclose(fin); \
        fclose(fout); \
        return ERR_BADSYM; \
    }

#define MAGIC_BYTES_SIZE 6
unsigned char magic_bytes[MAGIC_BYTES_SIZE] = {0x03, 0x00, 0x52, 0x4e, 0x41, 0x54}; // \x03\x00RNAT

int reg_index(const char *reg)
{
    if (strcmp(reg, "r0") == 0)
    {
        return 0;
    }
    if (strcmp(reg, "r1") == 0)
    {
        return 1;
    }
    if (strcmp(reg, "r2") == 0)
    {
        return 2;
    }
    if (strcmp(reg, "r3") == 0)
    {
        return 3;
    }
    return -1;
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: rassembler <input.asm>\n");
        return 1;
    }

    size_t argv1strlen = strlen(argv[1]);

    char output_path[argv1strlen + 4];
    strncpy(output_path, argv[1], argv1strlen);
    output_path[argv1strlen] = '\0';
    char *dot = strchr(output_path, '.');
    if (dot)
    {
        *dot = '\0';
    }
    strncat(output_path, ".lx", sizeof(output_path) - strlen(output_path) - 1);

    FILE *fin = fopen(argv[1], "r");
    FILE *fout = fopen(output_path, "wb");
    if (!fin || !fout)
    {
        perror("fopen");
        return 1;
    }

    fwrite(magic_bytes, MAGIC_BYTES_SIZE, 1, fout);

    char line[128];
    while (fgets(line, sizeof(line), fin))
    {
        char mnemonic[16];
        char operand1[16];
        char operand2[16];
        unsigned short encoded_instruction = 0;

        int n = sscanf(line, "%15s %15[^,], %15s", mnemonic, operand1, operand2);

        if (strcmp(mnemonic, "ldi") == 0 && n == 3)
        {
            int r = reg_index(operand1);
            int imm = atoi(operand2);
            VALIDATE_REG_INDEX(r);
            encoded_instruction = (OP_LDI << 12) | (r << 8) | (imm & 0xff);
        }
        else if (strcmp(mnemonic, "add") == 0 && n == 3)
        {
            int rd = reg_index(operand1);
            int rs = reg_index(operand2);
            VALIDATE_REG_INDEX(rd);
            VALIDATE_REG_INDEX(rs);
            encoded_instruction = (OP_ADD << 12) | (rd << 8) | (rs << 4);
        }
        else if (strcmp(mnemonic, "set") == 0 && n == 3)
        {
            int r = reg_index(operand1);
            int addr = atoi(operand2);
            VALIDATE_REG_INDEX(r);
            encoded_instruction = (OP_SET << 12) | (r << 8) | (addr & 0xff);
        }
        else if (strcmp(mnemonic, "hlt") == 0)
        {
            encoded_instruction = OP_HLT << 12;
        }
        else
        {
            fprintf(stderr, "Unknown instruction: %s\n", line);
            fclose(fin);
            fclose(fout);
            return ERR_ILLINT;
        }

        fwrite(&encoded_instruction, sizeof(encoded_instruction), 1, fout);
    }

    fclose(fin);
    fclose(fout);
    return 0;
}