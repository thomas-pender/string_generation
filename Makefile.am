ACLOCAL_AMFLAGS = -I m4

include_HEADERS = include/combinat.h include/boolean_matrix.h \
include/necklaces.h include/necklaces_fixed_defs.h \
include/combinat_funcs.h include/necklaces_aux_defs.h \
include/necklaces_unrestricted.h

lib_LTLIBRARIES = src/libcombinat.la
src_libcombinat_la_SOURCES = $(top_srcdir)/include/combinat.h \
$(top_srcdir)/src/boolean_matrix.cpp $(top_srcdir)/include/boolean_matrix.h \
$(top_srcdir)/src/combinat_funcs.cpp $(top_srcdir)/include/combinat_funcs.h \
$(top_srcdir)/include/necklaces.h $(top_srcdir)/include/necklaces_fixed_defs.h
src_libcombinat_la_CPPFLAGS = -I$(top_builddir)/src -I$(top_srcdir)/include
