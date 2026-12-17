
#ifndef STLSOFT_INCL_STLSOFT_FILESYSTEM_HPP_READ_LINE
#define STLSOFT_INCL_STLSOFT_FILESYSTEM_HPP_READ_LINE

# define STLSOFT_VER_STLSOFT_FILESYSTEM_HPP_READ_LINE_MAJOR     2
# define STLSOFT_VER_STLSOFT_FILESYSTEM_HPP_READ_LINE_MINOR     2
# define STLSOFT_VER_STLSOFT_FILESYSTEM_HPP_READ_LINE_REVISION  1
# define STLSOFT_VER_STLSOFT_FILESYSTEM_HPP_READ_LINE_EDIT      26

/* STLSOFT:FILE_DEPRECATED */

#if _STLSOFT_VER >= 0x010a0200
# error This file is now obsolete. Instead include the precise header file that you require
#else

# ifndef _STLSOFT_SUPPRESS_WARNING_IN_OBSOLETE_FILES
#  ifdef STLSOFT_PPF_pragma_message_SUPPORT
#   pragma message(__FILE__ "(" STLSOFT_STRINGIZE(__LINE__) "): This file is now obsolete and will be removed in a forthcoming version. Instead include the precise header file that you require")
#  endif
# endif

# include <stlsoft/filesystem/io_functions/read_line.hpp>
#endif

#endif /* !STLSOFT_INCL_STLSOFT_FILESYSTEM_HPP_READ_LINE */

/* ///////////////////////////// end of file //////////////////////////// */

