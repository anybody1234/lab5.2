#include <stdio.h>
#include <stdlib.h>

#include "instructions.h"

static const char *op_name(enum OpCode op)
{
    switch (op)
    {
    case OP_LA:
        return "LA";
    case OP_LV:
        return "LV";
    case OP_LC:
        return "LC";
    case OP_LI:
        return "LI";
    case OP_INT:
        return "INT";
    case OP_DCT:
        return "DCT";
    case OP_J:
        return "J";
    case OP_FJ:
        return "FJ";
    case OP_HL:
        return "HL";
    case OP_ST:
        return "ST";
    case OP_CALL:
        return "CALL";
    case OP_EP:
        return "EP";
    case OP_EF:
        return "EF";
    case OP_RC:
        return "RC";
    case OP_RI:
        return "RI";
    case OP_WRC:
        return "WRC";
    case OP_WRI:
        return "WRI";
    case OP_WLN:
        return "WLN";
    case OP_AD:
        return "AD";
    case OP_SB:
        return "SB";
    case OP_ML:
        return "ML";
    case OP_DV:
        return "DV";
    case OP_NEG:
        return "NEG";
    case OP_CV:
        return "CV";
    case OP_EQ:
        return "EQ";
    case OP_NE:
        return "NE";
    case OP_GT:
        return "GT";
    case OP_LT:
        return "LT";
    case OP_GE:
        return "GE";
    case OP_LE:
        return "LE";
    case OP_BP:
        return "BP";
    default:
        return "?";
    }
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <binary>\n", argv[0]);
        return 2;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f)
    {
        perror("fopen");
        return 2;
    }

    CodeBlock *cb = createCodeBlock(200000);
    loadCode(cb, f);
    fclose(f);

    for (int i = 0; i < cb->codeSize; i++)
    {
        Instruction *inst = &cb->code[i];
        printf("%d: %s %d %d\n", i, op_name(inst->op), inst->p, inst->q);
    }

    freeCodeBlock(cb);
    return 0;
}
