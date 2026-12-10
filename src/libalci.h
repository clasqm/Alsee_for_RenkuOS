// Author:		Ryan Westphal
// Description:	Header file for global functions usable by all alci programs

#ifndef __LIBALCI_H__
#define __LIBALCI_H__

#include <Bitmap.h>
#include <String.h>
#include <SupportDefs.h>

// Retrieval
BBitmap* FetchBitmap(const char* filename);

// Attribute stuff
status_t SetAttrString(const BString &file, const BString &name, const BString &value);
status_t SetAttrInt32(const BString &file, const BString &name, const int32 &value);

BString GetAttrString(const BString &file, const BString &name, BString def = "");
int32 GetAttrInt32(const BString &file, const BString &name, int32 def = B_ERROR);

#endif
