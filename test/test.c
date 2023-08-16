#include "../skf.h"
#include "../skf_ext.h"
#include <stdio.h>
int main(int argc, char *argv[])
{
    ULONG ret = SKF_LoadLibrary("C:\\Windows\\System32\\mtoken_gm3000.dll");
    if(ret == SAR_OK)
    {
        printf("SKF_LoadLibrary successfully.\n");
    }
    else
    {
        printf("SKF_LoadLibrary failed.\n");
    }
    return 0;
}