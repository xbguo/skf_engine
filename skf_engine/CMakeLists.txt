# skf_engine: OpenSSL ENGINE 接口适配（开发中）
# 让 OpenSSL 通过 ENGINE_by_id("skf_engine") 调用 UKey 里的密钥
#
# add_library(skf_engine SHARED
#     skf_engine.c
# )
# target_link_libraries(skf_engine PRIVATE skf_wrapper OpenSSL::Crypto)
# set_target_properties(skf_engine PROPERTIES PREFIX "")