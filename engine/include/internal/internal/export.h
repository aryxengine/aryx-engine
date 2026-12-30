#ifndef __INTERNAL_EXPORT_H__

#ifdef ARYX_WIN32

#ifdef ARYX_BUILD
#define API __declspec(__dllexport)
#else
#define API __declspec(__dllimport)
#endif /* ifdef ARYX_BUILD */

#endif /* ifdef ARYX_WIN32 */

#ifdef ARYX_LINUX
#define API __attribute__((visibility("default")))
#endif /* ifdef ARYX_LINUX */

#endif /* ifndef __INTERNAL_EXPORT_H__ */
