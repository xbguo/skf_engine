#include "../skf.h"
#include "../skf_ext.h"
#include <stdio.h>


#define RED_TEXT(TEXT) "\033[1;31m"TEXT"\033[0m"
#define GREEN_TEXT(TEXT) "\033[1;32m"TEXT"\033[0m"
#define YELLO_TEXT(TEXT) "\033[1;33m"TEXT"\033[0m"

#define PRINT_RED(FMT,...) printf(RED_TEXT(FMT),__VA_ARGS__)
#define PRINT_GRN(FMT,...) printf(GREEN_TEXT(FMT),__VA_ARGS__)
#define PRINT_YLO(FMT,...) printf(YELLO_TEXT(FMT),__VA_ARGS__)



void dump_null_seperator_buf(const char *prefix, char *buf, int len)
{
    char *start = buf;
    char * end = buf;
    char *last = buf + len;
    int index = 0;
    while(start < last && *start != '\0')
    {
        while(*end != '\0' && end < last) ++end;
        printf("%s[%d]: %s\n",prefix, index, start);
        ++end;
        start = end;
        ++index;
    }
    return;
}

void dump_ukey_dev_info(const char *prefix, const DEVINFO *info)
{
    printf("%s.Manufacturer: %s\n",prefix, info->Manufacturer);
    printf("%s.Issuer: %s\n",prefix, info->Issuer);
    printf("%s.Label: %s\n",prefix, info->Label);
    printf("%s.SerialNumber: %s\n",prefix, info->SerialNumber);
    return;
}

void dump_file_attr(const char *prefix, const FILEATTRIBUTE *attr)
{
    printf("%s.FileName: %s\n",prefix, attr->FileName);
    printf("%s.FileSize: %d\n",prefix, attr->FileSize);
    printf("%s.ReadRights: %d\n",prefix, attr->ReadRights);
    printf("%s.WriteRights: %d\n",prefix, attr->WriteRights);
    return;
}


ULONG try_load_library()
{
    ULONG ret = SKF_LoadLibrary("C:\\Windows\\System32\\mtoken_gm3000.dll");
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_LoadLibrary failed.\n");
        return FALSE;
    }
    PRINT_GRN("SKF_LoadLibrary check passed!\n");
    return TRUE;
}

ULONG try_device_manager(DEVHANDLE *dev_handle)
{
    ULONG len = 0;
    char *buf = NULL;
    ULONG ret = SKF_EnumDev(TRUE,(LPSTR)buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumDev 1 failed, err %d.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_EnumDev 1 check passed!\n");
    buf = (char *)malloc(len);
    if(buf == NULL)
    {
        PRINT_RED("Alloc memory for device name failed.\n");
        return FALSE;
    }
    ret = SKF_EnumDev(TRUE,(LPSTR)buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumDev 2 failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    PRINT_GRN("SKF_EnumDev 2 check passed!\n");
    dump_null_seperator_buf("\tDEV",buf,len);

    ULONG dev_state = 0;
    ret = SKF_GetDevState((LPSTR)buf,&dev_state);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GetDevState failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    PRINT_GRN("SKF_GetDevState check passed!\n");

    DEVHANDLE ukey_handle;
    ret = SKF_ConnectDev((LPSTR)buf, &ukey_handle);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_ConnectDev failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    PRINT_GRN("SKF_ConnectDev check passed!\n");
    DEVINFO ukey_info;
    ret = SKF_GetDevInfo(ukey_handle,&ukey_info);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GetDevInfo failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    free(buf);
    PRINT_GRN("SKF_GetDevInfo check passed!\n");
    dump_ukey_dev_info("\tDEVINFO",&ukey_info);

    if(dev_handle) *dev_handle = ukey_handle;

    PRINT_YLO("SKF_WaitForDevEvent check skipped!\n");
    PRINT_YLO("SKF_CancelWaitForDevEvent check skipped!\n");
    PRINT_YLO("SKF_DisConnectDev check skipped!\n");
    PRINT_YLO("SKF_SetLabel check skipped!\n");
    PRINT_YLO("SKF_LockDev check skipped!\n");
    PRINT_YLO("SKF_UnlockDev check skipped!\n");
    PRINT_YLO("SKF_Transmit check skipped!\n");

    return TRUE;
}

ULONG try_application_manger(DEVHANDLE dev_handle, HAPPLICATION *app_handle)
{
    ULONG len = 0;
    char *buf = NULL;
    ULONG  ret = SKF_EnumApplication(dev_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumApplication 1 failed, err %d.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_EnumApplication 1 check passed!\n");
    buf = malloc(len);
    if(buf == NULL)
    {
        PRINT_RED("Alloc memory for application name failed.\n");
        return FALSE;
    }
    ret = SKF_EnumApplication(dev_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumApplication 2 failed, err %d.\n", ret);
        free(buf);
        return FALSE;       
    }
    PRINT_GRN("SKF_EnumApplication 2 check passed!\n");
    dump_null_seperator_buf("\tAPP",buf,len);

    HAPPLICATION first_con_handle;
    ret = SKF_OpenApplication(dev_handle,(LPSTR)buf,&first_con_handle);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_OpenApplication failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    free(buf);
    PRINT_GRN("SKF_OpenApplication check passed!\n");

    if(app_handle) *app_handle = first_con_handle;

    PRINT_YLO("SKF_CreateApplication check skipped!\n");
    PRINT_YLO("SKF_DeleteApplication check skipped!\n");
    PRINT_YLO("SKF_CloseApplication check skipped!\n");

    return TRUE;
}

ULONG try_file_manager(HAPPLICATION app_handle)
{
    ULONG  len = 0;
    char *buf = NULL;
    ULONG ret = SKF_EnumFiles(app_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumFiles 1 failed, err %d.\n", ret);
        return FALSE;    
    }
    PRINT_GRN("SKF_EnumFiles 1 check passed!\n");
    buf = malloc(len);
    if(buf == NULL)
    {
        PRINT_RED("Alloc memory for file name failed.\n");
        return FALSE;
    }

    ret = SKF_EnumFiles(app_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumFiles 2 failed, err %d.\n", ret);
        free(buf);
        return FALSE;    
    }
    PRINT_GRN("SKF_EnumFiles 2 check passed!\n");
    
    dump_null_seperator_buf("\tFILE",buf,len);

    FILEATTRIBUTE file_attr;
    ret = SKF_GetFileInfo(app_handle,(LPSTR)buf,&file_attr);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GetFileInfo failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    PRINT_GRN("SKF_GetFileInfo check passed!\n");
    dump_file_attr("\tFILE[0]",&file_attr);
    free(buf);

    PRINT_YLO("SKF_CreateFile check skipped!\n");
    PRINT_YLO("SKF_DeleteFile check skipped!\n");
    PRINT_YLO("SKF_ReadFile check skipped!\n");
    PRINT_YLO("SKF_WriteFile check skipped!\n");

    return TRUE;
}


ULONG try_access_control(DEVHANDLE dev_handle, HAPPLICATION app_handle)
{
    ULONG maxRetryCount = 0;
    ULONG maxRemainRetryCount = 0;
    BOOL isDefaultPin = FALSE;
    ULONG ret = SKF_GetPINInfo(app_handle,ADMIN_TYPE,&maxRetryCount,&maxRemainRetryCount,&isDefaultPin);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GetPINInfo failed for Admin PIN, err %d.\n", ret);
    }
    else
    {
        PRINT_GRN("SKF_GetPINInfo for Admin PIN check passed!\n");
        printf("\tAdminPIN.max = %d\n",maxRetryCount);
        printf("\tAdminPIN.remain = %d\n",maxRemainRetryCount);
        printf("\tAdminPIN.default = %d\n",isDefaultPin);
    }

    ret = SKF_GetPINInfo(app_handle,USER_TYPE,&maxRetryCount,&maxRemainRetryCount,&isDefaultPin);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GetPINInfo failed for User PIN, err %d.\n", ret);
    }
    else
    {
        PRINT_GRN("SKF_GetPINInfo for User PIN check passed!\n");
        printf("\tUserPIN.max = %d\n",maxRetryCount);
        printf("\tUserPIN.remain = %d\n",maxRemainRetryCount);
        printf("\tUserPIN.default = %d\n",isDefaultPin);
    }
    ret = SKF_VerifyPIN(app_handle,USER_TYPE,"111111", &maxRemainRetryCount);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_VerifyPIN failed, err %d.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_VerifyPIN check passed!\n");

    PRINT_YLO("SKF_ChangeDevAuthKey check skipped!\n");
    PRINT_YLO("SKF_DevAuth check skipped!\n");
    PRINT_YLO("SKF_ChangePIN check skipped!\n");
    PRINT_YLO("SKF_UnblockPIN check skipped!\n");
    PRINT_YLO("SKF_ClearSecureState check skipped!\n");

    return TRUE;
}

ULONG try_container_manager(DEVHANDLE dev_handle, HAPPLICATION app_handle, HCONTAINER *con_handle)
{
    ULONG len = 0;
    char *buf = NULL;
    ULONG ret = SKF_EnumContainer(app_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumContainer 1 failed, err %d.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_EnumContainer 1 check passed!\n");
    buf = malloc(len);
    if(buf == NULL)
    {
        PRINT_RED("Alloc memory for container name failed.\n");
        return FALSE;
    }
    ret = SKF_EnumContainer(app_handle,buf,&len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_EnumContainer 2 failed, err %d.\n", ret);
        free(buf);
        return FALSE;       
    }
    PRINT_GRN("SKF_EnumContainer 2 check passed!\n");
    dump_null_seperator_buf("\tCON",buf,len);

    BOOL isOpenPass = FALSE;
    BOOL isGetTypePass = FALSE;
    BOOL isFoundSM2Con = FALSE;
    BOOL isClosePass = FALSE;
    /*try open a SM2 container*/
    HCONTAINER cur_con_handle;
    ULONG cur_con_type = 0;
    char *con_names = buf;
    char *con_names_end = buf + len;
    while(con_names < con_names_end &&  *con_names != '\0')
    {
        ret = SKF_OpenContainer(app_handle, con_names, &cur_con_handle);
        if(ret != SAR_OK)
        {
            PRINT_RED("SKF_OpenContainer failed, err %d.\n", ret);
            free(buf);
            return FALSE;
        }
        isOpenPass = TRUE;
        ret = SKF_GetContainerType(cur_con_handle,&cur_con_type);
        if(ret != SAR_OK)
        {
            PRINT_RED("SKF_GetContainerType failed, err %d.\n", ret);
            free(buf);
            return FALSE;
        }
        isGetTypePass = TRUE;
        if(cur_con_type == 2)
        {
            /*got it*/
            isFoundSM2Con = TRUE;
            break;
        }
        ret = SKF_CloseContainer(cur_con_handle);
        if(ret != SAR_OK)
        {
            PRINT_RED("SKF_CloseContainer failed, err %d.\n", ret);
            free(buf);
            return FALSE;
        }
        isClosePass = TRUE;
        /*goto current container name end.*/
        while(con_names < con_names_end && *con_names != '\0') ++con_names; 
        /*go to next container name begin.*/
        ++con_names;
    }

    free(buf);

    if(isOpenPass)
        PRINT_GRN("SKF_OpenContainer check passed!\n");

    if(isGetTypePass)
        PRINT_GRN("SKF_GetContainerType check passed!\n");

    if(isClosePass)
        PRINT_GRN("SKF_CloseContainer check passed!\n");

    if(!isFoundSM2Con)
    {
        printf("Not found SM2 container, stop check.");
        return FALSE;
    }

    *con_handle = cur_con_handle;

    PRINT_YLO("SKF_CreateContainer check skipped!\n");
    PRINT_YLO("SKF_DeleteContainer check skipped!\n");
    if(!isClosePass)
        PRINT_YLO("SKF_CloseContainer check skipped!\n");
    PRINT_YLO("SKF_ImportCertificate check skipped!\n");
    PRINT_YLO("SKF_ExportCertificate check skipped!\n");

    return TRUE;
}

ULONG try_generate_random(DEVHANDLE dev_handle)
{
    BYTE random_buf[32] = { 0 };
    ULONG random_len = sizeof(random_buf);
    ULONG ret = SKF_GenRandom(dev_handle, random_buf, random_len);
    if(ret != SAR_OK)
    {
        PRINT_RED("SKF_GenRandom failed, err %d.\n", ret);
        return FALSE;
    }
    PRINT_GRN("SKF_GenRandom check passed!\n");
    for(int i = 0; i < sizeof(random_buf); ++i)
    {
        if(i % 8 == 0) printf("\t");
        printf("%02X ",random_buf[i]);
        if(i % 8 == 7) printf("\n");
    }

    return TRUE;
}

ULONG try_crypto_service(DEVHANDLE dev_handle, HAPPLICATION app_handle, HCONTAINER con_handle)
{
    try_generate_random(dev_handle);
    printf("\n------------------------------------------\n");
    return TRUE;
}

int main(int argc, char *argv[])
{
    DEVHANDLE dev_handle;
    HAPPLICATION app_handle;
    HCONTAINER con_handle;
    ULONG check_ret = try_load_library();
    printf("\n------------------------------------------\n");
    if(check_ret == FALSE)
        return -1;
    
    check_ret = try_device_manager(&dev_handle);
    printf("\n------------------------------------------\n");

    if(check_ret == FALSE)
        return -1;
    
    check_ret = try_application_manger(dev_handle,&app_handle);
    printf("\n------------------------------------------\n");
    
    if(check_ret == FALSE)
        return -1;
    
    /*even failed, we also can do next check*/
    check_ret = try_file_manager(app_handle);
    printf("\n------------------------------------------\n");

    check_ret = try_access_control(dev_handle,app_handle);
    printf("\n------------------------------------------\n");

    if(check_ret == FALSE)
        return -1;

    check_ret = try_container_manager(dev_handle,app_handle,&con_handle);
    printf("\n------------------------------------------\n");

    try_crypto_service(dev_handle, app_handle, con_handle);

    return 0;
}