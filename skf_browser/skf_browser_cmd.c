#include "skf_browser_ctx.h"
#include "skf_ext.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

static void print_scope_path(skf_ctx_t *ctx)
{
    skf_scope_t s = skf_ctx_get_scope(ctx);
    switch (s) {
        case SCOPE_NONE:         printf("(none)"); break;
        case SCOPE_LIBRARY:      printf("<lib>"); break;
        case SCOPE_DEVICE:       printf("%s", skf_ctx_get_current_name(ctx)); break;
        case SCOPE_APPLICATION:  printf("%s", skf_ctx_get_current_name(ctx)); break;
        case SCOPE_CONTAINER:    printf("%s", skf_ctx_get_current_name(ctx)); break;
    }
}

static void print_prompt(skf_ctx_t *ctx)
{
    printf("\n[");
    print_scope_path(ctx);
    printf("]> ");
}

static const char *skf_err_str(ULONG code)
{
    switch (code) {
        case SAR_OK:                    return "成功";
        case SAR_FAIL:                  return "通用失败";
        case SAR_UNKNOWNERR:            return "未知错误";
        case SAR_NOTSUPPORTYETERR:      return "不支持的操作";
        case SAR_FILEERR:               return "文件操作错误";
        case SAR_INVALIDHANDLEERR:      return "无效句柄";
        case SAR_INVALIDPARAMETER:      return "参数错误";
        case SAR_READFILEERR:           return "读文件失败";
        case SAR_WRITEFILEERR:          return "写文件失败";
        case SAR_NAMELENERR:            return "名称长度超限";
        case SAR_KEYUSAGEERR:           return "密钥用途不匹配";
        case SAR_MODULUSLENERR:         return "密钥长度不匹配";
        case SAR_NOTINITIALIZEERR:      return "未初始化";
        case SAR_OBJERR:                return "对象错误";
        case SAR_MEMORYERR:             return "内存不足";
        case SAR_TIMEOUTERR:            return "操作超时";
        case SAR_INDATALENERR:          return "输入数据长度错误";
        case SAR_INDATAERR:             return "输入数据错误";
        case SAR_GENRANDERR:            return "生成随机数失败";
        case SAR_HASHOBJERR:            return "摘要对象错误";
        case SAR_HASHERR:               return "摘要运算错误";
        case SAR_GENRSAKEYERR:          return "生成 RSA 密钥失败";
        case SAR_RSAMODULUSLENERR:      return "RSA 模数长度错误";
        case SAR_CSPIMPRTPUBKEYERR:     return "导入公钥失败";
        case SAR_RSAENCERR:             return "RSA 加密失败";
        case SAR_RSADECERR:             return "RSA 解密失败";
        case SAR_HASHNOTEQUALERR:       return "摘要不匹配";
        case SAR_KEYNOTFOUNDERR:        return "未找到密钥";
        case SAR_CERTNOTFOUNDERR:       return "未找到证书";
        case SAR_NOTEXPORTERR:          return "密钥不可导出";
        case SAR_DECRYPTPADERR:         return "解密填充错误";
        case SAR_MACLENERR:             return "MAC 长度错误";
        case SAR_BUFFER_TOO_SMALL:      return "缓冲区太小";
        case SAR_KEYINFOTYPEERR:        return "密钥信息类型错误";
        case SAR_NOT_EVENTERR:          return "无事件";
        case SAR_DEVICE_REMOVED:        return "设备已拔出";
        case SAR_PIN_INCORRECT:         return "PIN 码错误";
        case SAR_PIN_LOCKED:            return "PIN 码已锁定（重试次数耗尽）";
        case SAR_PIN_INVALID:           return "PIN 码无效";
        case SAR_PIN_LEN_RANGE:         return "PIN 码长度超出范围";
        case SAR_USER_ALREADY_LOGGED_IN: return "用户已登录";
        case SAR_USER_PIN_NOT_INITIALIZED: return "用户 PIN 未初始化";
        case SAR_USER_TYPE_INVALID:     return "用户类型无效";
        case SAR_APPLICATION_NAME_INVALID: return "应用名称无效";
        case SAR_APPLICATION_EXIST:     return "应用已存在";
        case SAR_USER_NOT_LOGGED_IN:   return "用户未登录，请先 verify pin";
        case SAR_APPLICATION_NOT_EXIST: return "应用不存在";
        case SAR_FILE_ALREADY_EXIST:    return "文件已存在";
        case SAR_NO_ROOM:               return "存储空间不足";
        case SAR_FILE_NOT_EXIST:        return "文件不存在";
        case SAR_REACH_MAX_CONTAINER_COUNT: return "已达最大容器数量";
        default:                        return "未知错误码";
    }
}

static void print_err(const char *action, ULONG ret)
{
    if (ret == SAR_OK) return;
    printf("%s失败: 0x%08X - %s\n", action, ret, skf_err_str(ret));
}

static ULONG cmd_load(skf_ctx_t *ctx, int argc, char **argv)
{
    if (argc < 2) { printf("用法: load <skf动态库路径>\n"); return 0; }
    ULONG ret = skf_ctx_load_lib(ctx, argv[1]);
    if (ret == SAR_OK) printf("已加载 %s\n", argv[1]);
    else print_err("加载", ret);
    return 0;
}

static ULONG cmd_unload(skf_ctx_t *ctx, int argc, char **argv)
{
    ULONG ret = skf_ctx_unload_lib(ctx);
    if (ret == SAR_OK) printf("已卸载\n");
    else print_err("卸载", ret);
    return 0;
}

static const char *container_type_str(ULONG t)
{
    switch (t) {
        case SKF_CONTAINER_TYPE_RSA: return "RSA";
        case SKF_CONTAINER_TYPE_SM2: return "SM2";
        default: return "?";
    }
}

static ULONG cmd_ls(skf_ctx_t *ctx, int argc, char **argv)
{
    skf_scope_t s = skf_ctx_get_scope(ctx);

    if (argc >= 2 && strcmp(argv[1], "file") == 0) {
        ULONG ret = skf_ctx_enum_files(ctx);
        if (ret != SAR_OK) { print_err("枚举文件", ret); return 0; }
        ULONG count = skf_ctx_get_file_count(ctx);
        if (count == 0) { printf("无文件\n"); return 0; }
        for (ULONG i = 0; i < count; i++) {
            skf_file_info_t fi;
            if (skf_ctx_get_file_info(ctx, i, &fi) == SAR_OK)
                printf("  [%lu] %-32s %8lu B\n", (unsigned long)i, fi.name, (unsigned long)fi.size);
        }
        return 0;
    }

    switch (s) {
        case SCOPE_LIBRARY: {
            ULONG ret = skf_ctx_enum_devices(ctx);
            if (ret != SAR_OK) { print_err("枚举设备", ret); return 0; }
            ULONG count = skf_ctx_get_device_count(ctx);
            if (count == 0) { printf("未检测到 UKey\n"); return 0; }
            for (ULONG i = 0; i < count; i++) {
                const char *name;
                if (skf_ctx_get_device_name(ctx, i, &name) == SAR_OK)
                    printf("  [%lu] %s\n", (unsigned long)i, name);
            }
            break;
        }
        case SCOPE_DEVICE: {
            ULONG ret = skf_ctx_enum_apps(ctx);
            if (ret != SAR_OK) { print_err("枚举应用", ret); return 0; }
            ULONG count = skf_ctx_get_app_count(ctx);
            if (count == 0) { printf("无应用\n"); return 0; }
            for (ULONG i = 0; i < count; i++) {
                const char *name;
                if (skf_ctx_get_app_name(ctx, i, &name) == SAR_OK)
                    printf("  [%lu] %s\n", (unsigned long)i, name);
            }
            break;
        }
        case SCOPE_APPLICATION: {
            ULONG ret = skf_ctx_enum_containers(ctx);
            if (ret != SAR_OK) { print_err("枚举容器", ret); return 0; }
            ULONG count = skf_ctx_get_container_count(ctx);
            if (count == 0) { printf("无容器\n"); return 0; }
            for (ULONG i = 0; i < count; i++) {
                skf_container_info_t ci;
                if (skf_ctx_get_container_info(ctx, i, &ci) == SAR_OK)
                    printf("  [%lu] %-24s %s\n", (unsigned long)i, ci.name, container_type_str(ci.container_type));
            }
            break;
        }
        default:
            printf("当前层级没有可枚举的子节点\n");
            break;
    }
    return 0;
}

static ULONG cmd_cd(skf_ctx_t *ctx, int argc, char **argv)
{
    if (argc < 2) { printf("用法: cd <序号或名字>\n"); return 0; }
    ULONG ret = skf_ctx_cd(ctx, argv[1]);
    if (ret != SAR_OK) print_err("cd", ret);
    return 0;
}

static ULONG cmd_parent(skf_ctx_t *ctx, int argc, char **argv)
{
    ULONG ret = skf_ctx_parent(ctx);
    if (ret != SAR_OK) print_err("返回", ret);
    return 0;
}

static ULONG cmd_pwd(skf_ctx_t *ctx, int argc, char **argv)
{
    print_scope_path(ctx);
    printf("\n");
    return 0;
}

static ULONG cmd_verify_pin(skf_ctx_t *ctx, int argc, char **argv)
{
    if (skf_ctx_get_scope(ctx) != SCOPE_APPLICATION) {
        printf("需要先进入应用层级\n");
        return 0;
    }
    if (argc < 2) { printf("用法: verify pin <pin码>\n"); return 0; }
    ULONG remain = 0;
    ULONG ret = skf_ctx_verify_pin(ctx, FALSE, argv[2], &remain);
    if (ret == SAR_OK) printf("验证成功\n");
    else printf("PIN 验证失败: 0x%08X - %s (剩余重试次数: %lu)\n",
               ret, skf_err_str(ret), (unsigned long)remain);
    return 0;
}

static ULONG cmd_cat(skf_ctx_t *ctx, int argc, char **argv)
{
    if (skf_ctx_get_scope(ctx) != SCOPE_APPLICATION) {
        printf("需要先进入应用层级\n");
        return 0;
    }
    if (argc < 2) { printf("用法: cat <文件名或序号>\n"); return 0; }

    BYTE buf[1024];
    ULONG read = 0;
    ULONG ret = skf_ctx_read_file(ctx, argv[1], 0, buf, sizeof(buf), &read);
    if (ret != SAR_OK) { print_err("读取", ret); return 0; }

    for (ULONG i = 0; i < read; i++) {
        if (i % 16 == 0) {
            if (i > 0) printf("\n");
            printf("%04lx  ", (unsigned long)i);
        }
        printf("%02X ", buf[i]);
    }
    printf("\n%lu bytes total\n", (unsigned long)read);
    return 0;
}

static ULONG cmd_devinfo(skf_ctx_t *ctx, int argc, char **argv)
{
    if (skf_ctx_get_scope(ctx) < SCOPE_DEVICE) {
        printf("需要先连接设备\n");
        return 0;
    }

    DEVINFO info;
    ULONG ret = skf_ctx_get_dev_info(ctx, &info);
    if (ret != SAR_OK) { print_err("获取设备信息", ret); return 0; }

    printf("厂商: %s\n", info.Manufacturer);
    printf("发行商: %s\n", info.Issuer);
    printf("标签: %s\n", info.Label);
    printf("序列号: %s\n", info.SerialNumber);
    printf("硬件版本: %d.%d\n", info.HWVersion.major, info.HWVersion.minor);
    printf("固件版本: %d.%d\n", info.FirmwareVersion.major, info.FirmwareVersion.minor);
    printf("对称算法能力: 0x%08X\n", info.AlgSymCap);
    printf("非对称算法能力: 0x%08X\n", info.AlgAsymCap);
    printf("摘要算法能力: 0x%08X\n", info.AlgHashCap);
    printf("设备总空间: %lu bytes\n", (unsigned long)info.TotalSpace);
    printf("剩余空间: %lu bytes\n", (unsigned long)info.FreeSpace);
    return 0;
}

static ULONG cmd_pininfo(skf_ctx_t *ctx, int argc, char **argv)
{
    if (skf_ctx_get_scope(ctx) < SCOPE_APPLICATION) {
        printf("需要先进入应用层级\n");
        return 0;
    }

    BOOL admin = FALSE;
    if (argc >= 2 && strcmp(argv[1], "admin") == 0) admin = TRUE;

    ULONG max_retry = 0, remain = 0;
    BOOL is_default = FALSE;
    ULONG ret = skf_ctx_get_pin_info(ctx, admin, &max_retry, &remain, &is_default);
    if (ret != SAR_OK) { print_err("获取 PIN 信息", ret); return 0; }

    printf("%s PIN:\n", admin ? "Admin" : "User");
    printf("  最大重试次数: %lu\n", (unsigned long)max_retry);
    printf("  剩余重试次数: %lu\n", (unsigned long)remain);
    printf("  是否默认 PIN: %s\n", is_default ? "是" : "否");
    return 0;
}

static ULONG cmd_cert(skf_ctx_t *ctx, int argc, char **argv)
{
    if (skf_ctx_get_scope(ctx) != SCOPE_CONTAINER) {
        printf("需要先进入容器层级\n");
        return 0;
    }
    if (argc < 2) {
        printf("用法: cert info | cert export <文件> | cert verify\n");
        return 0;
    }

    if (strcmp(argv[1], "info") == 0 || strcmp(argv[1], "export") == 0) {
        BYTE buf[4096];
        ULONG len = 0;
        ULONG ret = skf_ctx_export_certificate(ctx, TRUE, buf, sizeof(buf), &len);
        if (ret != SAR_OK) { print_err("导出证书", ret); return 0; }

        if (strcmp(argv[1], "export") == 0) {
            if (argc < 3) { printf("用法: cert export <文件路径>\n"); return 0; }
            FILE *f = fopen(argv[2], "wb");
            if (!f) { printf("无法打开文件: %s\n", argv[2]); return 0; }
            fwrite(buf, 1, len, f);
            fclose(f);
            printf("证书已写入 %s (%lu bytes)\n", argv[2], (unsigned long)len);
        } else {
            printf("证书长度: %lu bytes\n", (unsigned long)len);
            for (ULONG i = 0; i < len; i++) {
                if (i % 16 == 0) {
                    if (i > 0) printf("\n");
                    printf("%04lx  ", (unsigned long)i);
                }
                printf("%02X ", buf[i]);
            }
            printf("\n%lu bytes total\n", (unsigned long)len);
        }
        return 0;
    }

    if (strcmp(argv[1], "verify") == 0) {
        BOOL match = FALSE;
        ULONG ret = skf_ctx_cert_verify(ctx, &match);
        if (ret != SAR_OK) { print_err("cert verify", ret); return 0; }
        if (match) printf("公钥与容器私钥匹配 ✓\n");
        else printf("公钥与容器私钥不匹配 ✗\n");
        return 0;
    }

    printf("用法: cert info | cert export <文件> | cert verify\n");
    return 0;
}

static ULONG cmd_pubkey(skf_ctx_t *ctx, int argc, char **argv)
{
    if (skf_ctx_get_scope(ctx) != SCOPE_CONTAINER) {
        printf("需要先进入容器层级\n");
        return 0;
    }
    if (argc < 2 || strcmp(argv[1], "export") != 0) {
        printf("用法: pubkey export\n");
        return 0;
    }

    ULONG con_type = 0;
    DEVHANDLE dev = NULL;
    // 先通过 GetContainerType 判断类型，但 ctx 层没暴露这个，换个思路
    // 直接尝试导出 SM2，失败再尝试 RSA
    ECCPUBLICKEYBLOB ecc;
    memset(&ecc, 0, sizeof(ecc));
    ULONG ecc_len = sizeof(ecc);
    ULONG ret = skf_ctx_export_public_key(ctx, TRUE, &ecc, &ecc_len);
    if (ret == SAR_OK) {
        printf("SM2 公钥:\n");
        printf("  X: ");
        for (ULONG i = 0; i < sizeof(ecc.XCoordinate); i++) printf("%02X", ecc.XCoordinate[i]);
        printf("\n  Y: ");
        for (ULONG i = 0; i < sizeof(ecc.YCoordinate); i++) printf("%02X", ecc.YCoordinate[i]);
        printf("\n");
        return 0;
    }

    RSAPUBLICKEYBLOB rsa;
    memset(&rsa, 0, sizeof(rsa));
    ULONG rsa_len = sizeof(rsa);
    ret = skf_ctx_export_public_key(ctx, TRUE, &rsa, &rsa_len);
    if (ret == SAR_OK) {
        printf("RSA 公钥:\n");
        printf("  算法ID: 0x%08X\n", rsa.AlgID);
        printf("  模数长度: %lu bits\n", (unsigned long)rsa.BitLen);
        printf("  指数: ");
        for (ULONG i = 0; i < sizeof(rsa.PublicExponent); i++) printf("%02X", rsa.PublicExponent[i]);
        printf("\n  模数: ");
        ULONG mod_len = (rsa.BitLen + 7) / 8;
        if (mod_len > MAX_RSA_MODULUS_LEN) mod_len = MAX_RSA_MODULUS_LEN;
        for (ULONG i = 0; i < mod_len; i++) printf("%02X", rsa.Modulus[i]);
        printf("\n");
        return 0;
    }

    print_err("导出公钥", ret);
    return 0;
}

static ULONG cmd_help(skf_ctx_t *ctx, int argc, char **argv)
{
    printf("命令:\n");
    printf("  load <path>           加载厂商 SKF 动态库\n");
    printf("  unload                卸载\n");
    printf("  ls                    枚举当前层子节点\n");
    printf("  ls file               枚举当前应用下的文件\n");
    printf("  cd <序号或名字>        进入下一层\n");
    printf("  ..                    返回上一层\n");
    printf("  pwd                   显示当前路径\n");
    printf("  devinfo               设备信息 (设备层+)\n");
    printf("  pininfo [admin]       PIN 信息 (应用层+)\n");
    printf("  verify pin <pin>      验证 User PIN (应用层+)\n");
    printf("  cat <文件名或序号>     读取文件内容 (应用层+)\n");
    printf("  cert info             导出证书 DER hex (容器层)\n");
    printf("  cert export <文件>     导出证书到文件 (容器层)\n");
    printf("  cert verify           自检公私钥匹配 (容器层)\n");
    printf("  pubkey export         导出容器公钥 (容器层)\n");
    printf("  help                  显示帮助\n");
    printf("  exit                  退出\n");
    return 0;
}

typedef ULONG (*cmd_fn)(skf_ctx_t *ctx, int argc, char **argv);

static struct {
    const char *name;
    cmd_fn      fn;
} cmd_table[] = {
    {"load",        cmd_load},
    {"unload",      cmd_unload},
    {"ls",          cmd_ls},
    {"cd",          cmd_cd},
    {"..",          cmd_parent},
    {"cd..",        cmd_parent},
    {"pwd",         cmd_pwd},
    {"devinfo",     cmd_devinfo},
    {"pininfo",     cmd_pininfo},
    {"verify",      cmd_verify_pin},
    {"cat",         cmd_cat},
    {"cert",        cmd_cert},
    {"pubkey",      cmd_pubkey},
    {"help",        cmd_help},
    {NULL, NULL},
};

static void parse_line(char *line, int *argc, char **argv)
{
    *argc = 0;
    char *p = line;
    while (*p && *argc < 16) {
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0') break;
        argv[(*argc)++] = p;
        while (*p && *p != ' ' && *p != '\t') p++;
        if (*p) { *p = '\0'; p++; }
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    skf_ctx_t *ctx = skf_ctx_new();
    if (!ctx) { fprintf(stderr, "分配内存失败\n"); return 1; }

    char line[1024];
    char *argv[16];
    int argc;

    printf("skf_browser - UKey 浏览工具\n");
    printf("输入 help 查看命令\n");

    while (1) {
        print_prompt(ctx);
        if (fgets(line, sizeof(line), stdin) == NULL) break;

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') continue;

        parse_line(line, &argc, argv);
        if (argc == 0) continue;

        if (strcmp(argv[0], "exit") == 0 || strcmp(argv[0], "quit") == 0) break;

        ULONG found = 0;
        for (int i = 0; cmd_table[i].name; i++) {
            if (strcmp(argv[0], cmd_table[i].name) == 0) {
                cmd_table[i].fn(ctx, argc, argv);
                found = 1;
                break;
            }
        }
        if (!found) printf("未知命令: %s (输入 help)\n", argv[0]);
    }

    skf_ctx_free(ctx);
    return 0;
}