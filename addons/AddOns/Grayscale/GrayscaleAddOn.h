/*
 * Copyright 2003, Heikki Suhonen
 * Distributed under the terms of the MIT License.
 *
 * Authors:
 * 		Heikki Suhonen <heikki.suhonen@gmail.com>
 *
 */
#ifndef GRAY_SCALE_ADD_ON_H
#define GRAY_SCALE_ADD_ON_H


#include "FlexBitmap.h"
#include "Manipulator.h"


class GrayscaleAddOnManipulator : public Manipulator {
	Selection*	selection;

public:
				GrayscaleAddOnManipulator(FlexBitmap*);

	FlexBitmap*	ManipulateBitmap(FlexBitmap*, BStatusBar*);
	const char*	ReturnHelpString();
	const char*	ReturnName();
	void		SetSelection(Selection* new_selection)
					{ selection = new_selection; };
};

#endif
