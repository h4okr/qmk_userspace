#SRC += ../aokb/shift/custom_shift.c
# VPATH et noms nus : un « ../ » dans SRC placerait les objets hors du dossier propre au clavier.
VPATH += $(USER_PATH)/../aokb/auel/keys
SRC += custom_keys.c
#SRC += ../aokb/auel/keys/custom_shift.c
SRC += layer_keys.c
SRC += lighting.c
SRC += scripts.c
SRC += utilities.c