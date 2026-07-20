####
# config/CMakeLists.txt:
#
# Project-level configuration overrides for the encryption reference.
####
register_fprime_config(
        encryption_reference_config
    CONFIGURATION_OVERRIDES
        "${CMAKE_CURRENT_LIST_DIR}/SdlsSaRouterCfg.fpp"
        "${CMAKE_CURRENT_LIST_DIR}/ComCcsdsSdlsConfig.fpp"
    INTERFACE
)
