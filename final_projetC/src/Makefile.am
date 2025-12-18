## Process this file with automake to produce Makefile.in

bin_PROGRAMS = gymnase

gymnase_SOURCES = \
	main.c \
	support.c \
	interface.c \
	callbacks.c \
	common.c

gymnase_CFLAGS = \
	-DPACKAGE_DATA_DIR=\""$(datadir)"\" \
	-DPACKAGE_LOCALE_DIR=\""$(localedir)"\" \
	@pkgconfig_CFLAGS@

gymnase_LDADD = @pkgconfig_LIBS@
