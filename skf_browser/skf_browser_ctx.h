#ifndef __SKF_BROWSER_CTX_H__
#define __SKF_BROWSER_CTX_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "skf.h"

typedef enum {
    SCOPE_NONE = 0,
    SCOPE_LIBRARY,
    SCOPE_DEVICE,
    SCOPE_APPLICATION,
    SCOPE_CONTAINER,
} skf_scope_t;

typedef struct skf_ctx skf_ctx_t;

skf_ctx_t *skf_ctx_new(void);
void       skf_ctx_free(skf_ctx_t *ctx);

skf_scope_t skf_ctx_get_scope(skf_ctx_t *ctx);

const char *skf_ctx_get_current_name(skf_ctx_t *ctx);

ULONG skf_ctx_load_lib(skf_ctx_t *ctx, const char *path);
ULONG skf_ctx_unload_lib(skf_ctx_t *ctx);

ULONG skf_ctx_enum_devices(skf_ctx_t *ctx);
ULONG skf_ctx_enum_apps(skf_ctx_t *ctx);
ULONG skf_ctx_enum_containers(skf_ctx_t *ctx);
ULONG skf_ctx_enum_files(skf_ctx_t *ctx);

typedef struct {
    const char *name;
    ULONG       container_type;
} skf_container_info_t;

typedef struct {
    const char    *name;
    ULONG          size;
    ULONG          read_rights;
    ULONG          write_rights;
} skf_file_info_t;

ULONG skf_ctx_get_device_count(skf_ctx_t *ctx);
ULONG skf_ctx_get_device_name(skf_ctx_t *ctx, ULONG index, const char **out_name);

ULONG skf_ctx_get_app_count(skf_ctx_t *ctx);
ULONG skf_ctx_get_app_name(skf_ctx_t *ctx, ULONG index, const char **out_name);

ULONG skf_ctx_get_container_count(skf_ctx_t *ctx);
ULONG skf_ctx_get_container_info(skf_ctx_t *ctx, ULONG index, skf_container_info_t *out_info);

ULONG skf_ctx_get_file_count(skf_ctx_t *ctx);
ULONG skf_ctx_get_file_info(skf_ctx_t *ctx, ULONG index, skf_file_info_t *out_info);

ULONG skf_ctx_cd(skf_ctx_t *ctx, const char *target);
ULONG skf_ctx_parent(skf_ctx_t *ctx);

ULONG skf_ctx_verify_pin(skf_ctx_t *ctx, BOOL admin, const char *pin, ULONG *out_remain);

ULONG skf_ctx_read_file(skf_ctx_t *ctx, const char *name_or_index, ULONG offset, BYTE *out_buf, ULONG buf_size, ULONG *out_read);

ULONG skf_ctx_get_dev_info(skf_ctx_t *ctx, DEVINFO *out_info);

ULONG skf_ctx_get_pin_info(skf_ctx_t *ctx, BOOL admin, ULONG *out_max_retry, ULONG *out_remain_retry, BOOL *out_is_default);

ULONG skf_ctx_export_certificate(skf_ctx_t *ctx, BOOL sign_flag, BYTE *out_buf, ULONG buf_size, ULONG *out_len);

ULONG skf_ctx_export_public_key(skf_ctx_t *ctx, BOOL sign_flag, void *out_blob, ULONG *inout_blob_len);

ULONG skf_ctx_cert_verify(skf_ctx_t *ctx, BOOL *out_match);

#ifdef __cplusplus
}
#endif

#endif