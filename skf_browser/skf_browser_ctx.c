#include "skf_browser_ctx.h"
#include "skf_ext.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define CONTAINER_TYPE_RSA 1
#define CONTAINER_TYPE_SM2 2

typedef struct {
    char **names;
    ULONG  count;
    BOOL   enumerated;
} name_list_t;

typedef struct {
    char          **names;
    ULONG          count;
    BOOL           enumerated;
    ULONG         *types;
} container_list_t;

typedef struct {
    char              **names;
    ULONG              count;
    BOOL               enumerated;
    FILEATTRIBUTE     *attrs;
} file_list_t;

struct skf_ctx {
    skf_scope_t scope;
    BOOL        lib_loaded;
    char       *lib_path;

    char *current_dev_name;
    DEVHANDLE dev;
    name_list_t devices;

    char *current_app_name;
    HAPPLICATION app;
    name_list_t apps;

    char *current_container_name;
    HCONTAINER container;
    container_list_t containers;

    file_list_t files;

    BOOL pin_verified;
};

static void name_list_free(name_list_t *list)
{
    if (!list) return;
    for (ULONG i = 0; i < list->count; i++) free(list->names[i]);
    free(list->names);
    list->names = NULL;
    list->count = 0;
    list->enumerated = FALSE;
}

static void container_list_free(container_list_t *list)
{
    if (!list) return;
    for (ULONG i = 0; i < list->count; i++) free(list->names[i]);
    free(list->names);
    free(list->types);
    list->names = NULL;
    list->types = NULL;
    list->count = 0;
    list->enumerated = FALSE;
}

static void file_list_free(file_list_t *list)
{
    if (!list) return;
    for (ULONG i = 0; i < list->count; i++) free(list->names[i]);
    free(list->names);
    free(list->attrs);
    list->names = NULL;
    list->attrs = NULL;
    list->count = 0;
    list->enumerated = FALSE;
}

static void split_null_sep_buf(const char *buf, ULONG buf_len, char ***out_arr, ULONG *out_count)
{
    *out_arr = NULL;
    *out_count = 0;

    ULONG cap = 8;
    *out_arr = (char **)malloc(cap * sizeof(char *));
    if (!*out_arr) return;

    ULONG count = 0;
    const char *p = buf;
    const char *end = buf + buf_len;
    while (p < end && *p != '\0') {
        if (count >= cap) {
            cap *= 2;
            char **tmp = (char **)realloc(*out_arr, cap * sizeof(char *));
            if (!tmp) break;
            *out_arr = tmp;
        }
        (*out_arr)[count] = strdup(p);
        if ((*out_arr)[count]) count++;
        while (p < end && *p != '\0') p++;
        if (p < end) p++;
    }
    *out_count = count;
}

skf_ctx_t *skf_ctx_new(void)
{
    skf_ctx_t *ctx = (skf_ctx_t *)calloc(1, sizeof(skf_ctx_t));
    return ctx;
}

void skf_ctx_free(skf_ctx_t *ctx)
{
    if (!ctx) return;

    if (ctx->container) {
        SKF_CloseContainer(ctx->container);
        ctx->container = NULL;
    }
    if (ctx->app) {
        SKF_CloseApplication(ctx->app);
        ctx->app = NULL;
    }
    if (ctx->dev) {
        SKF_DisConnectDev(ctx->dev);
        ctx->dev = NULL;
    }
    if (ctx->lib_loaded) {
        SKF_UnloadLibrary();
        ctx->lib_loaded = FALSE;
    }

    free(ctx->lib_path);
    free(ctx->current_dev_name);
    free(ctx->current_app_name);
    free(ctx->current_container_name);

    name_list_free(&ctx->devices);
    name_list_free(&ctx->apps);
    container_list_free(&ctx->containers);
    file_list_free(&ctx->files);

    free(ctx);
}

skf_scope_t skf_ctx_get_scope(skf_ctx_t *ctx)
{
    return ctx ? ctx->scope : SCOPE_NONE;
}

const char *skf_ctx_get_current_name(skf_ctx_t *ctx)
{
    if (!ctx) return NULL;
    switch (ctx->scope) {
        case SCOPE_DEVICE:    return ctx->current_dev_name;
        case SCOPE_APPLICATION: return ctx->current_app_name;
        case SCOPE_CONTAINER: return ctx->current_container_name;
        default:              return NULL;
    }
}

ULONG skf_ctx_load_lib(skf_ctx_t *ctx, const char *path)
{
    if (!ctx || !path) return -1;
    if (ctx->lib_loaded) return -1;

    ULONG ret = SKF_LoadLibrary(path);
    if (ret != SAR_OK) return ret;

    ctx->lib_loaded = TRUE;
    ctx->lib_path = strdup(path);
    ctx->scope = SCOPE_LIBRARY;
    return SAR_OK;
}

ULONG skf_ctx_unload_lib(skf_ctx_t *ctx)
{
    if (!ctx || !ctx->lib_loaded) return -1;

    if (ctx->container) {
        SKF_CloseContainer(ctx->container);
        ctx->container = NULL;
    }
    if (ctx->app) {
        SKF_CloseApplication(ctx->app);
        ctx->app = NULL;
    }
    if (ctx->dev) {
        SKF_DisConnectDev(ctx->dev);
        ctx->dev = NULL;
    }

    ULONG ret = SKF_UnloadLibrary();
    if (ret != SAR_OK) return ret;

    ctx->lib_loaded = FALSE;
    ctx->scope = SCOPE_NONE;
    free(ctx->lib_path); ctx->lib_path = NULL;
    free(ctx->current_dev_name); ctx->current_dev_name = NULL;
    free(ctx->current_app_name); ctx->current_app_name = NULL;
    free(ctx->current_container_name); ctx->current_container_name = NULL;
    name_list_free(&ctx->devices);
    name_list_free(&ctx->apps);
    container_list_free(&ctx->containers);
    file_list_free(&ctx->files);
    ctx->pin_verified = FALSE;
    return SAR_OK;
}

ULONG skf_ctx_enum_devices(skf_ctx_t *ctx)
{
    if (!ctx || !ctx->lib_loaded) return -1;
    if (ctx->devices.enumerated) return SAR_OK;

    ULONG len = 0;
    ULONG ret = SKF_EnumDev(TRUE, NULL, &len);
    if (ret != SAR_OK) return ret;

    char *buf = (char *)malloc(len);
    if (!buf) return -1;
    ret = SKF_EnumDev(TRUE, buf, &len);
    if (ret != SAR_OK) { free(buf); return ret; }

    name_list_free(&ctx->devices);
    split_null_sep_buf(buf, len, &ctx->devices.names, &ctx->devices.count);
    ctx->devices.enumerated = TRUE;
    free(buf);
    return SAR_OK;
}

ULONG skf_ctx_enum_apps(skf_ctx_t *ctx)
{
    if (!ctx || ctx->scope < SCOPE_DEVICE) return -1;
    if (ctx->apps.enumerated) return SAR_OK;

    ULONG len = 0;
    ULONG ret = SKF_EnumApplication(ctx->dev, NULL, &len);
    if (ret != SAR_OK) return ret;

    char *buf = (char *)malloc(len);
    if (!buf) return -1;
    ret = SKF_EnumApplication(ctx->dev, buf, &len);
    if (ret != SAR_OK) { free(buf); return ret; }

    name_list_free(&ctx->apps);
    split_null_sep_buf(buf, len, &ctx->apps.names, &ctx->apps.count);
    ctx->apps.enumerated = TRUE;
    free(buf);
    return SAR_OK;
}

ULONG skf_ctx_enum_containers(skf_ctx_t *ctx)
{
    if (!ctx || ctx->scope < SCOPE_APPLICATION) return -1;
    if (ctx->containers.enumerated) return SAR_OK;

    ULONG len = 0;
    ULONG ret = SKF_EnumContainer(ctx->app, NULL, &len);
    if (ret != SAR_OK) return ret;

    char *buf = (char *)malloc(len);
    if (!buf) return -1;
    ret = SKF_EnumContainer(ctx->app, buf, &len);
    if (ret != SAR_OK) { free(buf); return ret; }

    char **names = NULL;
    ULONG count = 0;
    split_null_sep_buf(buf, len, &names, &count);
    free(buf);

    ULONG *types = (ULONG *)calloc(count, sizeof(ULONG));
    if (!types) {
        for (ULONG i = 0; i < count; i++) free(names[i]);
        free(names);
        return -1;
    }

    HCONTAINER tmp_h = NULL;
    for (ULONG i = 0; i < count; i++) {
        ret = SKF_OpenContainer(ctx->app, names[i], &tmp_h);
        if (ret == SAR_OK) {
            ULONG t = 0;
            SKF_GetContainerType(tmp_h, &t);
            types[i] = t;
            SKF_CloseContainer(tmp_h);
            tmp_h = NULL;
        }
    }

    container_list_free(&ctx->containers);
    ctx->containers.names = names;
    ctx->containers.types = types;
    ctx->containers.count = count;
    ctx->containers.enumerated = TRUE;
    return SAR_OK;
}

ULONG skf_ctx_enum_files(skf_ctx_t *ctx)
{
    if (!ctx || ctx->scope < SCOPE_APPLICATION) return -1;
    if (ctx->files.enumerated) return SAR_OK;

    ULONG len = 0;
    ULONG ret = SKF_EnumFiles(ctx->app, NULL, &len);
    if (ret != SAR_OK) return ret;

    char *buf = (char *)malloc(len);
    if (!buf) return -1;
    ret = SKF_EnumFiles(ctx->app, buf, &len);
    if (ret != SAR_OK) { free(buf); return ret; }

    char **names = NULL;
    ULONG count = 0;
    split_null_sep_buf(buf, len, &names, &count);
    free(buf);

    FILEATTRIBUTE *attrs = (FILEATTRIBUTE *)calloc(count, sizeof(FILEATTRIBUTE));
    if (!attrs) {
        for (ULONG i = 0; i < count; i++) free(names[i]);
        free(names);
        return -1;
    }

    for (ULONG i = 0; i < count; i++) {
        SKF_GetFileInfo(ctx->app, names[i], &attrs[i]);
    }

    file_list_free(&ctx->files);
    ctx->files.names = names;
    ctx->files.attrs = attrs;
    ctx->files.count = count;
    ctx->files.enumerated = TRUE;
    return SAR_OK;
}

ULONG skf_ctx_get_device_count(skf_ctx_t *ctx)   { return ctx ? ctx->devices.count : 0; }
ULONG skf_ctx_get_app_count(skf_ctx_t *ctx)      { return ctx ? ctx->apps.count : 0; }
ULONG skf_ctx_get_container_count(skf_ctx_t *ctx){ return ctx ? ctx->containers.count : 0; }
ULONG skf_ctx_get_file_count(skf_ctx_t *ctx)     { return ctx ? ctx->files.count : 0; }

ULONG skf_ctx_get_device_name(skf_ctx_t *ctx, ULONG index, const char **out_name)
{
    if (!ctx || !out_name) return -1;
    if (index >= ctx->devices.count) return -1;
    *out_name = ctx->devices.names[index];
    return SAR_OK;
}

ULONG skf_ctx_get_app_name(skf_ctx_t *ctx, ULONG index, const char **out_name)
{
    if (!ctx || !out_name) return -1;
    if (index >= ctx->apps.count) return -1;
    *out_name = ctx->apps.names[index];
    return SAR_OK;
}

ULONG skf_ctx_get_container_info(skf_ctx_t *ctx, ULONG index, skf_container_info_t *out_info)
{
    if (!ctx || !out_info) return -1;
    if (index >= ctx->containers.count) return -1;
    out_info->name = ctx->containers.names[index];
    out_info->container_type = ctx->containers.types[index];
    return SAR_OK;
}

ULONG skf_ctx_get_file_info(skf_ctx_t *ctx, ULONG index, skf_file_info_t *out_info)
{
    if (!ctx || !out_info) return -1;
    if (index >= ctx->files.count) return -1;
    out_info->name = ctx->files.names[index];
    out_info->size = ctx->files.attrs[index].FileSize;
    out_info->read_rights = ctx->files.attrs[index].ReadRights;
    out_info->write_rights = ctx->files.attrs[index].WriteRights;
    return SAR_OK;
}

static ULONG resolve_name_or_index(const char *target, char **names, ULONG count, ULONG *out_index)
{
    if (!target || !names) return -1;

    if (target[0] >= '0' && target[0] <= '9') {
        char *end;
        unsigned long idx = strtoul(target, &end, 10);
        if (end != target && *end == '\0' && idx < count) {
            *out_index = (ULONG)idx;
            return SAR_OK;
        }
    }

    for (ULONG i = 0; i < count; i++) {
        if (strcmp(target, names[i]) == 0) {
            *out_index = i;
            return SAR_OK;
        }
    }
    return -1;
}

static void clear_container_layer(skf_ctx_t *ctx)
{
    if (ctx->container) {
        SKF_CloseContainer(ctx->container);
        ctx->container = NULL;
    }
    free(ctx->current_container_name); ctx->current_container_name = NULL;
    container_list_free(&ctx->containers);
}

static void clear_app_layer(skf_ctx_t *ctx)
{
    clear_container_layer(ctx);
    if (ctx->app) {
        SKF_CloseApplication(ctx->app);
        ctx->app = NULL;
    }
    free(ctx->current_app_name); ctx->current_app_name = NULL;
    name_list_free(&ctx->apps);
    file_list_free(&ctx->files);
    ctx->pin_verified = FALSE;
}

static void clear_device_layer(skf_ctx_t *ctx)
{
    clear_app_layer(ctx);
    if (ctx->dev) {
        SKF_DisConnectDev(ctx->dev);
        ctx->dev = NULL;
    }
    free(ctx->current_dev_name); ctx->current_dev_name = NULL;
    name_list_free(&ctx->devices);
}

ULONG skf_ctx_cd(skf_ctx_t *ctx, const char *target)
{
    if (!ctx || !target) return -1;
    if (!ctx->lib_loaded) return -1;

    switch (ctx->scope) {
        case SCOPE_LIBRARY: {
            ULONG ret = skf_ctx_enum_devices(ctx);
            if (ret != SAR_OK) return ret;

            ULONG idx;
            if (resolve_name_or_index(target, ctx->devices.names, ctx->devices.count, &idx) != SAR_OK)
                return -1;

            const char *name = ctx->devices.names[idx];
            DEVHANDLE new_dev = NULL;
            ret = SKF_ConnectDev((LPSTR)name, &new_dev);
            if (ret != SAR_OK) return ret;

            name_list_t saved_devices = ctx->devices;
            name_list_t empty_nl = {0};
            ctx->devices = empty_nl;
            clear_device_layer(ctx);
            ctx->devices = saved_devices;

            ctx->current_dev_name = strdup(name);
            ctx->dev = new_dev;
            ctx->scope = SCOPE_DEVICE;
            return SAR_OK;
        }

        case SCOPE_DEVICE: {
            ULONG ret = skf_ctx_enum_apps(ctx);
            if (ret != SAR_OK) return ret;

            ULONG idx;
            if (resolve_name_or_index(target, ctx->apps.names, ctx->apps.count, &idx) != SAR_OK)
                return -1;

            const char *name = ctx->apps.names[idx];
            HAPPLICATION new_app = NULL;
            ret = SKF_OpenApplication(ctx->dev, (LPSTR)name, &new_app);
            if (ret != SAR_OK) return ret;

            name_list_t saved_apps = ctx->apps;
            name_list_t empty_nl = {0};
            ctx->apps = empty_nl;
            clear_app_layer(ctx);
            ctx->apps = saved_apps;

            ctx->current_app_name = strdup(name);
            ctx->app = new_app;
            ctx->scope = SCOPE_APPLICATION;
            return SAR_OK;
        }

        case SCOPE_APPLICATION: {
            ULONG ret = skf_ctx_enum_containers(ctx);
            if (ret != SAR_OK) return ret;

            ULONG idx;
            if (resolve_name_or_index(target, ctx->containers.names, ctx->containers.count, &idx) != SAR_OK)
                return -1;

            const char *name = ctx->containers.names[idx];
            HCONTAINER new_con = NULL;
            ret = SKF_OpenContainer(ctx->app, (LPSTR)name, &new_con);
            if (ret != SAR_OK) return ret;

            container_list_t saved_cons = ctx->containers;
            container_list_t empty_cl = {0};
            ctx->containers = empty_cl;
            clear_container_layer(ctx);
            ctx->containers = saved_cons;

            ctx->current_container_name = strdup(name);
            ctx->container = new_con;
            ctx->scope = SCOPE_CONTAINER;
            return SAR_OK;
        }

        default:
            return -1;
    }
}

ULONG skf_ctx_parent(skf_ctx_t *ctx)
{
    if (!ctx) return -1;

    switch (ctx->scope) {
        case SCOPE_CONTAINER:
            if (ctx->container) {
                SKF_CloseContainer(ctx->container);
                ctx->container = NULL;
            }
            free(ctx->current_container_name);
            ctx->current_container_name = NULL;
            ctx->scope = SCOPE_APPLICATION;
            return SAR_OK;

        case SCOPE_APPLICATION:
            if (ctx->app) {
                SKF_CloseApplication(ctx->app);
                ctx->app = NULL;
            }
            free(ctx->current_app_name);
            ctx->current_app_name = NULL;
            file_list_free(&ctx->files);
            name_list_free(&ctx->apps);
            ctx->pin_verified = FALSE;
            ctx->scope = SCOPE_DEVICE;
            return SAR_OK;

        case SCOPE_DEVICE:
            if (ctx->dev) {
                SKF_DisConnectDev(ctx->dev);
                ctx->dev = NULL;
            }
            free(ctx->current_dev_name);
            ctx->current_dev_name = NULL;
            name_list_free(&ctx->devices);
            ctx->scope = SCOPE_LIBRARY;
            return SAR_OK;

        default:
            return -1;
    }
}

ULONG skf_ctx_verify_pin(skf_ctx_t *ctx, BOOL admin, const char *pin, ULONG *out_remain)
{
    if (!ctx || ctx->scope != SCOPE_APPLICATION || !ctx->app) return -1;
    if (!pin) return -1;

    ULONG type = admin ? ADMIN_TYPE : USER_TYPE;
    ULONG remain = 0;
    ULONG ret = SKF_VerifyPIN(ctx->app, type, (LPSTR)pin, &remain);
    if (ret == SAR_OK) {
        ctx->pin_verified = TRUE;
    }
    if (out_remain) *out_remain = remain;
    return ret;
}

ULONG skf_ctx_read_file(skf_ctx_t *ctx, const char *name_or_index, ULONG offset, BYTE *out_buf, ULONG buf_size, ULONG *out_read)
{
    if (!ctx || ctx->scope != SCOPE_APPLICATION || !ctx->app) return -1;
    if (!name_or_index || !out_buf || !out_read) return -1;

    ULONG ret = skf_ctx_enum_files(ctx);
    if (ret != SAR_OK) return ret;

    ULONG idx;
    if (resolve_name_or_index(name_or_index, ctx->files.names, ctx->files.count, &idx) != SAR_OK)
        return -1;

    ULONG read = buf_size;
    ret = SKF_ReadFile(ctx->app, ctx->files.names[idx], offset, buf_size, out_buf, &read);
    if (ret == SAR_OK) *out_read = read;
    return ret;
}

ULONG skf_ctx_get_dev_info(skf_ctx_t *ctx, DEVINFO *out_info)
{
    if (!ctx || !out_info || !ctx->dev) return -1;
    return SKF_GetDevInfo(ctx->dev, out_info);
}

ULONG skf_ctx_get_pin_info(skf_ctx_t *ctx, BOOL admin, ULONG *out_max_retry, ULONG *out_remain_retry, BOOL *out_is_default)
{
    if (!ctx || !ctx->app) return -1;

    ULONG type = admin ? ADMIN_TYPE : USER_TYPE;
    ULONG max_retry = 0, remain = 0;
    BOOL is_default = FALSE;

    ULONG ret = SKF_GetPINInfo(ctx->app, type, &max_retry, &remain, &is_default);
    if (ret != SAR_OK) return ret;

    if (out_max_retry)  *out_max_retry = max_retry;
    if (out_remain_retry) *out_remain_retry = remain;
    if (out_is_default) *out_is_default = is_default;
    return SAR_OK;
}

ULONG skf_ctx_export_certificate(skf_ctx_t *ctx, BOOL sign_flag, BYTE *out_buf, ULONG buf_size, ULONG *out_len)
{
    if (!ctx || !ctx->container) return -1;
    if (!out_buf || !out_len) return -1;

    ULONG len = buf_size;
    ULONG ret = SKF_ExportCertificate(ctx->container, sign_flag, out_buf, &len);
    if (ret != SAR_OK) return ret;
    *out_len = len;
    return SAR_OK;
}

ULONG skf_ctx_export_public_key(skf_ctx_t *ctx, BOOL sign_flag, void *out_blob, ULONG *inout_blob_len)
{
    if (!ctx || !ctx->container) return -1;
    if (!out_blob || !inout_blob_len) return -1;

    ULONG ret = SKF_ExportPublicKey(ctx->container, sign_flag, (BYTE *)out_blob, inout_blob_len);
    return ret;
}

ULONG skf_ctx_cert_verify(skf_ctx_t *ctx, BOOL *out_match)
{
    if (!ctx || !ctx->container || !ctx->dev) return -1;
    if (!out_match) return -1;

    ULONG con_type = 0;
    ULONG ret = SKF_GetContainerType(ctx->container, &con_type);
    if (ret != SAR_OK) return ret;

    BYTE random[32];
    ret = SKF_GenRandom(ctx->dev, random, sizeof(random));
    if (ret != SAR_OK) return ret;

    *out_match = FALSE;

    if (con_type == CONTAINER_TYPE_RSA) {
        ULONG sig_len = 256;
        BYTE sig[256];
        ret = SKF_RSASignData(ctx->container, random, sizeof(random), sig, &sig_len);
        if (ret != SAR_OK) return ret;

        RSAPUBLICKEYBLOB pub;
        memset(&pub, 0, sizeof(pub));
        ULONG pub_len = sizeof(pub);
        ret = SKF_ExportPublicKey(ctx->container, TRUE, (BYTE *)&pub, &pub_len);
        if (ret != SAR_OK) return ret;

        ret = SKF_RSAVerify(ctx->dev, &pub, random, sizeof(random), sig, sig_len);
        if (ret != SAR_OK) return ret;

        *out_match = TRUE;
        return SAR_OK;
    }

    if (con_type == CONTAINER_TYPE_SM2) {
        ECCSIGNATUREBLOB sig;
        memset(&sig, 0, sizeof(sig));
        ret = SKF_ECCSignData(ctx->container, random, sizeof(random), &sig);
        if (ret != SAR_OK) return ret;

        ECCPUBLICKEYBLOB pub;
        memset(&pub, 0, sizeof(pub));
        ULONG pub_len = sizeof(pub);
        ret = SKF_ExportPublicKey(ctx->container, TRUE, (BYTE *)&pub, &pub_len);
        if (ret != SAR_OK) return ret;

        ret = SKF_ECCVerify(ctx->dev, &pub, random, sizeof(random), &sig);
        if (ret != SAR_OK) return ret;

        *out_match = TRUE;
        return SAR_OK;
    }

    return -1;
}