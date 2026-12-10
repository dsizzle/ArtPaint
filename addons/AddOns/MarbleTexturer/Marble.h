/*
 * Copyright 2003, Heikki Suhonen
 * Distributed under the terms of the MIT License.
 *
 * Authors:
 * 		Heikki Suhonen <heikki.suhonen@gmail.com>
 *
 */
#ifndef MARBLE_H
#define MARBLE_H


#include "FlexBitmap.h"
#include "Manipulator.h"


class ManipulatorInformer;

class MarbleManipulator : public Manipulator {
		FlexBitmap*	source_bitmap;
		FlexBitmap*	target_bitmap;
		BStatusBar*	progress_bar;

		FlexBitmap*	spare_copy_bitmap;

		ManipulatorInformer	*informer;

static	int32		thread_entry(void*);
		int32		thread_function(int32);

		float		marble_amount(float);
		int			processor_count;
		Selection*	selection;

public:
					MarbleManipulator(ManipulatorInformer*);
					~MarbleManipulator();

		FlexBitmap*	ManipulateBitmap(FlexBitmap*, BStatusBar*);
		const char*	ReturnHelpString();
		const char*	ReturnName();
		void		SetSelection(Selection* new_selection)
						{ selection = new_selection; };
};

#endif
