PRODUCT_PACKAGES += \
        libpq \
        rkpq_tool_server

ifneq (,$(filter rk3588, $(strip $(TARGET_BOARD_PLATFORM))))
    PRODUCT_PACKAGES += \
        librkswpq \
        rkaipq820_sd_model_rknn140.rknn \
        rkaipq820_sr_model0_rknn140.rknn \
        rkaipq820_sr_model1_rknn140.rknn \
        pq_init
endif

ifneq (,$(filter rk3576, $(strip $(TARGET_BOARD_PLATFORM))))
    PRODUCT_PACKAGES += \
        librkhwpq
endif

# SELinux配置
BOARD_SEPOLICY_DIRS += hardware/rockchip/libpq/pq_init/sepolicy
