#ifndef MMENU_H
#define MMENU_H
/* Стаб libmmenu (Onion). Совместим по сигнатурам с реальной библиотекой,
 * но ничего не делает: порты стартуют, горячая клавиша неактивна.
 * Врезка для будущего overlay помечена TODO. */
int mmenu_init(void);
int mmenu_show(int argc, char **argv);
void mmenu_quit(void);
#endif
