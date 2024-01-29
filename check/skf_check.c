#include "../skf.h"
#include "../skf_ext.h"
#include <stdio.h>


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
        printf("SKF_LoadLibrary failed.\n");
        return FALSE;
    }
    printf("SKF_LoadLibrary check passed!\n");
    return TRUE;
}

ULONG try_device_manager(DEVHANDLE *dev_handle)
{
    ULONG len = 0;
    char *buf = NULL;
    ULONG ret = SKF_EnumDev(TRUE,(LPSTR)buf,&len);
    if(ret != SAR_OK)
    {
        printf("SKF_EnumDev 1 failed, err %d.\n", ret);
        return FALSE;
    }
    printf("SKF_EnumDev 1 check passed!\n");
    buf = (char *)malloc(len);
    if(buf == NULL)
    {
        printf("Alloc memory for device name failed.\n");
        return FALSE;
    }
    ret = SKF_EnumDev(TRUE,(LPSTR)buf,&len);
    if(ret != SAR_OK)
    {
        printf("SKF_EnumDev 2 failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    printf("SKF_EnumDev 2 check passed!\n");
    dump_null_seperator_buf("    DEV",buf,len);

    ULONG dev_state = 0;
    ret = SKF_GetDevState((LPSTR)buf,&dev_state);
    if(ret != SAR_OK)
    {
        printf("SKF_GetDevState failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    printf("SKF_GetDevState check passed!\n");

    DEVHANDLE ukey_handle;
    ret = SKF_ConnectDev((LPSTR)buf, &ukey_handle);
    if(ret != SAR_OK)
    {
        printf("SKF_ConnectDev failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    printf("SKF_ConnectDev check passed!\n");
    DEVINFO ukey_info;
    ret = SKF_GetDevInfo(ukey_handle,&ukey_info);
    if(ret != SAR_OK)
    {
        printf("SKF_GetDevInfo failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    free(buf);
    printf("SKF_GetDevInfo check passed!\n");
    dump_ukey_dev_info("    DEVINFO",&ukey_info);

    if(dev_handle) *dev_handle = ukey_handle;

    printf("SKF_WaitForDevEvent check skipped!\n");
    printf("SKF_CancelWaitForDevEvent check skipped!\n");
    printf("SKF_DisConnectDev check skipped!\n");
    printf("SKF_SetLabel check skipped!\n");
    printf("SKF_LockDev check skipped!\n");
    printf("SKF_UnlockDev check skipped!\n");
    printf("SKF_Transmit check skipped!\n");

    return TRUE;
}

ULONG try_application_manger(DEVHANDLE dev_handle, HAPPLICATION *app_handle)
{
    ULONG len = 0;
    char *buf = NULL;
    ULONG  ret = SKF_EnumApplication(dev_handle,buf,&len);
    if(ret != SAR_OK)
    {
        printf("SKF_EnumApplication 1 failed, err %d.\n", ret);
        return FALSE;
    }
    printf("SKF_EnumApplication 1 check passed!\n");
    buf = malloc(len);
    if(buf == NULL)
    {
        printf("Alloc memory for application name failed.\n");
        return FALSE;
    }
    ret = SKF_EnumApplication(dev_handle,buf,&len);
    if(ret != SAR_OK)
    {
        printf("SKF_EnumApplication 2 failed, err %d.\n", ret);
        free(buf);
        return FALSE;       
    }
    printf("SKF_EnumApplication 2 check passed!\n");
    dump_null_seperator_buf("    APP",buf,len);

    HAPPLICATION first_con_handle;
    ret = SKF_OpenApplication(dev_handle,(LPSTR)buf,&first_con_handle);
    if(ret != SAR_OK)
    {
        printf("SKF_OpenApplication failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    free(buf);
    printf("SKF_OpenApplication check passed!\n");

    if(app_handle) *app_handle = first_con_handle;

    printf("SKF_CreateApplication check skipped!\n");
    printf("SKF_DeleteApplication check skipped!\n");
    printf("SKF_CloseApplication check skipped!\n");

    return TRUE;
}

ULONG try_file_manager(HAPPLICATION app_handle)
{
    ULONG  len = 0;
    char *buf = NULL;
    ULONG ret = SKF_EnumFiles(app_handle,buf,&len);
    if(ret != SAR_OK)
    {
        printf("SKF_EnumFiles 1 failed, err %d.\n", ret);
        return FALSE;    
    }
    printf("SKF_EnumFiles 1 check passed!\n");
    buf = malloc(len);
    if(buf == NULL)
    {
        printf("Alloc memory for file name failed.\n");
        return FALSE;
    }

    ret = SKF_EnumFiles(app_handle,buf,&len);
    if(ret != SAR_OK)
    {
        printf("SKF_EnumFiles 2 failed, err %d.\n", ret);
        free(buf);
        return FALSE;    
    }
    printf("SKF_EnumFiles 2 check passed!\n");
    
    dump_null_seperator_buf("    FILE",buf,len);

    FILEATTRIBUTE file_attr;
    ret = SKF_GetFileInfo(app_handle,(LPSTR)buf,&file_attr);
    if(ret != SAR_OK)
    {
        printf("SKF_GetFileInfo failed, err %d.\n", ret);
        free(buf);
        return FALSE;
    }
    printf("SKF_GetFileInfo check passed!\n");
    dump_file_attr("    FILE[0]",&file_attr);
    free(buf);

    printf("SKF_CreateFile check skipped!\n");
    printf("SKF_DeleteFile check skipped!\n");
    printf("SKF_ReadFile check skipped!\n");
    printf("SKF_WriteFile check skipped!\n");

    return TRUE;
}


ULONG try_access_control(DEVHANDLE dev_handle)
{
    return TRUE;
}

int main(int argc, char *argv[])
{
    DEVHANDLE dev_handle;
    HAPPLICATION app_handle;
    HCONTAINER con_handle;
    ULONG check_ret = try_load_library();

    if(check_ret == FALSE)
        return -1;
    
    check_ret = try_device_manager(&dev_handle);

    if(check_ret == FALSE)
        return -1;
    
    check_ret = try_application_manger(dev_handle,&app_handle);
    
    if(check_ret == FALSE)
        return -1;
    
    check_ret = try_file_manager(app_handle);

    check_ret = try_access_control(dev_handle);


    return 0;
}