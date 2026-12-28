# Commun aux dispositions AUEL de l’ID75 ; chaque keymap peut couper l’éclairage (RGB_MATRIX_ENABLE = no)
CAPS_WORD_ENABLE = yes
LAYER_LOCK_ENABLE = yes
EXTRAKEY_ENABLE = yes
SEND_STRING_ENABLE = yes
DYNAMIC_MACRO_ENABLE = yes
KEY_LOCK_ENABLE = yes
MOUSEKEY_ENABLE = yes
NKRO_ENABLE = yes
COMMAND_ENABLE = no

SRC += ../aokb/auel/keys/custom_keys.c
SRC += ../aokb/auel/keys/layer_keys.c
SRC += ../aokb/auel/keys/scripts.c
SRC += ../aokb/auel/keys/utilities.c
ifneq ($(strip $(RGB_MATRIX_ENABLE)), no)
SRC += ../aokb/auel/keys/lighting.c
endif
