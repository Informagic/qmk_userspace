# Set any rules.mk overrides for your specific keymap here.
# See rules at https://docs.qmk.fm/#/config_options?id=the-rulesmk-file
CONSOLE_ENABLE = yes
COMMAND_ENABLE = no
ORYX_ENABLE = no # saves space in the firmware
SPACE_CADET_ENABLE = no
COMBO_ENABLE = yes
LTO_ENABLE = yes
UNICODE_ENABLE = no
UNICODEMAP_ENABLE = yes
MOUSEKEY_ENABLE = yes
DEBOUNCE_TYPE = sym_defer_pk

SRC += disco.c neo2chars.c
