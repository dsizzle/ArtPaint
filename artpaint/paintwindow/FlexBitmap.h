/*
 * Copyright 2026, YourName
 * All rights reserved. Distributed under the terms of the MIT license.
 */
#ifndef FLEX_BITMAP_H
#define FLEX_BITMAP_H


#include <Bitmap.h>
#include <GraphicsDefs.h>
#include <Message.h>
#include <Point.h>
#include <Rect.h>
#include <View.h>


class FlexBitmap {
public:
				FlexBitmap(BRect bounds, color_space colorSpace, bool acceptsViews = false, 
					bool needsContiguous = false);
				FlexBitmap(const FlexBitmap* source, bool acceptsViews = false, 
					bool needsContiguous = false);
				FlexBitmap(const BBitmap* source, bool acceptsViews = false, 
					bool needsContiguous = false);	
				FlexBitmap(BMessage* data);
				~FlexBitmap();
				
	void		SetBitmap(BBitmap* new_bitmap);
	void		SetBitmap(FlexBitmap* new_bitmap);
	BBitmap*	Bitmap() const { return fBitmap; }
	bool		IsValid() { return fBitmap->IsValid(); }
	void*		Bits();			
	void*		RawBits() { return fBitmap->Bits(); }
	size_t		BitsLength() const; 
	size_t		RawBitsLength() const { return fBitmap->BitsLength(); }
	int32		BytesPerRow() const;
	int32		RawBytesPerRow() const { return fBitmap->BytesPerRow(); }
	BRect		Bounds() { return fViewBounds; }
	BRect		RawBounds() { return fBitmap->Bounds(); } 
	void		SetOffset(BPoint new_offset);
	void		SetOffset(float x, float y) { SetOffset(BPoint(x, y)); }
	BPoint		Offset() const { return fOffset; }
	status_t	LockBits() { return fBitmap->LockBits(); }
	void		UnlockBits() { fBitmap->UnlockBits(); }
	bool		Lock() { return fBitmap->Lock(); }
	void		Unlock() { fBitmap->Unlock(); }
	void		AddChild(BView* view) { fBitmap->AddChild(view); }
	BView*		ChildAt(int32 index) { return fBitmap->ChildAt(index); }
	color_space ColorSpace() { return fBitmap->ColorSpace(); }
	status_t	ImportBits(const void* data, int32 length, int32 bpr, int32 offset, 
					color_space colorSpace);
					
	status_t	Archive(BMessage* data, bool deep = true) const;
static BArchivable* Instantiate(BMessage* data);

private:
	BBitmap* 	fBitmap;
	BRect		fViewBounds;
	BPoint		fOffset;
	size_t		bytesPerPixel;
};

#endif // FLEX_BITMAP_H
