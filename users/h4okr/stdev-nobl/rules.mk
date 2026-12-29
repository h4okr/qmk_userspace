#SRC += ../aokb/shift/custom_shift.c
# VPATH et noms nus : un « ../ » dans SRC placerait les objets hors du dossier propre au clavier.
VPATH += $(USER_PATH)/../aokb/keys
SRC += auel.c
SRC += azerty.c
SRC += utilities.c