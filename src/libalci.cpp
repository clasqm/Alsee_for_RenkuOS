// Author:		Ryan Westphal
// Description:	Global helper functions used by AlSee
//
// The original BeOS program linked against a libalci library that is not
// part of this source tree.  The functions below are the ones AlSee needs,
// reimplemented on the current Storage and Translation kits.

#include <Bitmap.h>
#include <BitmapStream.h>
#include <Entry.h>
#include <File.h>
#include <TranslatorRoster.h>
#include <TypeConstants.h>

#include <stdio.h>
#include <string.h>

#include "libalci.h"


BBitmap* FetchBitmap(const char* filename)
{
	if (filename == NULL)
		return NULL;

	// Resolve links and aliases before reading the file
	BEntry entry(filename, true);
	if (entry.InitCheck() != B_OK || !entry.IsFile())
		return NULL;

	BFile file(&entry, B_READ_ONLY);
	if (file.InitCheck() != B_OK)
		return NULL;

	BTranslatorRoster* roster = BTranslatorRoster::Default();
	if (roster == NULL)
		return NULL;

	BBitmapStream stream;
	BBitmap* bitmap = NULL;

	// Let the roster pick the input format and hand back a bitmap
	// Translate(source, info, ioExtension, destination, wantOutType)
	if (roster->Translate(&file, NULL, NULL, &stream,
			B_TRANSLATOR_BITMAP) != B_OK)
		return NULL;

	if (stream.DetachBitmap(&bitmap) != B_OK)
		return NULL;

	return bitmap;
}


status_t SetAttrInt32(const BString &file, const BString &name, const int32 &value)
{
	BFile node(file.String(), B_READ_WRITE | B_CREATE_FILE);
	status_t status = node.InitCheck();
	if (status != B_OK)
		return status;

	ssize_t written = node.WriteAttr(name.String(), B_INT32_TYPE, 0,
		&value, sizeof(int32));
	if (written < 0)
		return (status_t)written;

	return written == (ssize_t)sizeof(int32) ? B_OK : B_ERROR;
}


int32 GetAttrInt32(const BString &file, const BString &name, int32 def)
{
	BFile node(file.String(), B_READ_ONLY);
	if (node.InitCheck() != B_OK)
		return def;

	int32 value = 0;
	ssize_t bytesRead = node.ReadAttr(name.String(), B_INT32_TYPE, 0,
		&value, sizeof(int32));
	if (bytesRead != (ssize_t)sizeof(int32))
		return def;

	return value;
}


status_t SetAttrString(const BString &file, const BString &name,
	const BString &value)
{
	BFile node(file.String(), B_READ_WRITE | B_CREATE_FILE);
	status_t status = node.InitCheck();
	if (status != B_OK)
		return status;

	// Store the terminator as well so the reader gets a whole string
	ssize_t written = node.WriteAttr(name.String(), B_STRING_TYPE, 0,
		value.String(), value.Length() + 1);
	if (written < 0)
		return (status_t)written;

	return written == (ssize_t)(value.Length() + 1) ? B_OK : B_ERROR;
}


BString GetAttrString(const BString &file, const BString &name, BString def)
{
	BFile node(file.String(), B_READ_ONLY);
	if (node.InitCheck() != B_OK)
		return def;

	char buffer[1024];
	ssize_t bytesRead = node.ReadAttr(name.String(), B_STRING_TYPE, 0,
		buffer, sizeof(buffer) - 1);
	if (bytesRead <= 0)
		return def;

	buffer[bytesRead] = '\0';
	return BString(buffer);
}
