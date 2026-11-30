# skf_card: 虚拟智能卡 —— GM/T 0016 SKF 接口的纯软件实现（规划中）
# 产出 virtual_skf.dll，可直接被 skf_wrapper 的 SKF_LoadLibrary 加载
# 用于没有硬件 UKey 时的应用开发和 CI 测试
#
# add_library(virtual_skf SHARED
#     virtual_skf.c
# )