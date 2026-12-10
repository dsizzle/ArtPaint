/*
 * Copyright 2026, YourName
 * All rights reserved. Distributed under the terms of the MIT license.
 */


#include "FlexBitmap.h"

FlexBitmap::FlexBitmap(BRect bounds, color_space colorSpace, bool acceptsViews, 
					bool needsContiguous) 
{
	fBitmap = new BBitmap(bounds, colorSpace, acceptsViews, needsContiguous);
	
	fViewBounds = fBitmap->Bounds();
	fOffset = BPoint(0, 0);
	if (get_pixel_size_for(colorSpace, &bytesPerPixel, NULL, NULL) != B_OK)
		bytesPerPixel = 1;  	 
}


FlexBitmap::FlexBitmap(const FlexBitmap* source, bool acceptsViews, 
					bool needsContiguous)
{
	fBitmap = new BBitmap(source->Bitmap(), acceptsViews, needsContiguous);
	
	fViewBounds = fBitmap->Bounds();
	
	fOffset = source->Offset();
	if (get_pixel_size_for(fBitmap->ColorSpace(), &bytesPerPixel, NULL, NULL) != B_OK)
		bytesPerPixel = 1;  	 
}


FlexBitmap::FlexBitmap(const BBitmap* source, bool acceptsViews, 
					bool needsContiguous)
{
	fBitmap = new BBitmap(source, acceptsViews, needsContiguous);
	
	fViewBounds = fBitmap->Bounds();
	fOffset = BPoint(0, 0);
	if (get_pixel_size_for(fBitmap->ColorSpace(), &bytesPerPixel, NULL, NULL) != B_OK)
		bytesPerPixel = 1;  	 
}

FlexBitmap::FlexBitmap(BMessage* data)
{
	fBitmap = new BBitmap(data);
	
	fViewBounds = fBitmap->Bounds();
	fOffset = BPoint(0, 0);
	if (get_pixel_size_for(fBitmap->ColorSpace(), &bytesPerPixel, NULL, NULL) != B_OK)
		bytesPerPixel = 1;  	 
}
				

FlexBitmap::~FlexBitmap() 
{
	if (fBitmap != NULL) {
		delete fBitmap;
		fBitmap = NULL;
	}
}


void
FlexBitmap::SetBitmap(BBitmap* new_bitmap)
{
	delete fBitmap;
	fBitmap = new_bitmap;
	fViewBounds = fBitmap->Bounds();
	fOffset = BPoint(0, 0);
	if (get_pixel_size_for(fBitmap->ColorSpace(), &bytesPerPixel, NULL, NULL) != B_OK)
		bytesPerPixel = 1;  	 
}


void
FlexBitmap::SetBitmap(FlexBitmap* new_bitmap)
{
	delete fBitmap;
	fBitmap = new_bitmap->Bitmap();
	fViewBounds = fBitmap->Bounds();
	fOffset = new_bitmap->Offset();
	if (get_pixel_size_for(fBitmap->ColorSpace(), &bytesPerPixel, NULL, NULL) != B_OK)
		bytesPerPixel = 1;  	 
}


void*
FlexBitmap::Bits()
{
	int32 bpr = fBitmap->BytesPerRow() / bytesPerPixel;
	int32* bits = (int32*)fBitmap->Bits();
	
	return (void*)(bits + (int32)fOffset.x + ((int32)fOffset.y * bpr)); 
}


int32 
FlexBitmap::BytesPerRow() const
{
	return ceil(fViewBounds.Width() + 0.5) * bytesPerPixel;
}


size_t
FlexBitmap::BitsLength() const
{
	return ceil(fViewBounds.Width() + 0.5) * ceil(fViewBounds.Height() + 0.5) * bytesPerPixel;
}


void
FlexBitmap::SetOffset(BPoint new_offset)
{
	BRect bounds = fBitmap->Bounds();
	
	uint32 newWidth = new_offset.x + fViewBounds.Width();
	uint32 newHeight = new_offset.y + fViewBounds.Height();
	
	if (newWidth > bounds.Width() ||
		newHeight > bounds.Height()) {
		
		color_space colorSpace = fBitmap->ColorSpace();
		
		fBitmap->LockBits();
		BBitmap* newBitmap = new BBitmap(BRect(0, 0, newWidth, newHeight), colorSpace);
		if (get_pixel_size_for(colorSpace, &bytesPerPixel, NULL, NULL) != B_OK)
			bytesPerPixel = 1;  	 

		newBitmap->LockBits();
		uint32* newBits = (uint32*)newBitmap->Bits();
		uint32 newBpr = newBitmap->BytesPerRow() / bytesPerPixel;
		uint32* oldBits = (uint32*)fBitmap->Bits();
		uint32 oldBpr = fBitmap->BytesPerRow() / bytesPerPixel;
		uint32 oldHeight = fBitmap->Bounds().Height();
		
		for (uint32 y = 0; y < newBitmap->Bounds().Height(); ++y) {
			for (uint32 x = 0; x < newBitmap->Bounds().Width(); ++x) {
				uint32 pixel = 0;
				if (x < oldBpr && y < oldHeight) 
					pixel = *(oldBits + x + y * oldBpr);
				
				*(newBits + x + y * newBpr) = pixel;
			}
		}
		
		fBitmap->UnlockBits();
		
		delete fBitmap;
		fBitmap = NULL;
		fBitmap = newBitmap;
		newBitmap->UnlockBits();
	}
	
	fOffset = new_offset;

}


status_t	
FlexBitmap::ImportBits(const void* data, int32 length, int32 bpr, int32 offset, 
					color_space colorSpace)
{
	status_t status =  fBitmap->ImportBits(data, length, bpr, offset, colorSpace);
	
	if (status == B_OK) {
		fViewBounds = fBitmap->Bounds();
		fOffset = BPoint(0, 0);
		if (get_pixel_size_for(colorSpace, &bytesPerPixel, NULL, NULL) != B_OK)
			bytesPerPixel = 1;  	 
	}
		
	return status;
}


status_t
FlexBitmap::Archive(BMessage* data, bool deep) const 
{
	return fBitmap->Archive(data, deep);
}


BArchivable* 
FlexBitmap::Instantiate(BMessage* data)
{
	return BBitmap::Instantiate(data);
}