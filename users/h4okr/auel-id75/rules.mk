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

# VPATH et noms nus : un « ../ » dans SRC placerait les objets hors du dossier propre au clavier.
VPATH += $(USER_PATH)/../aokb/auel/keys
SRC += custom_keys.c
SRC += layer_keys.c
SRC += scripts.c
SRC += utilities.c
ifneq ($(strip $(RGB_MATRIX_ENABLE)), no)
SRC += lighting.c
endif
