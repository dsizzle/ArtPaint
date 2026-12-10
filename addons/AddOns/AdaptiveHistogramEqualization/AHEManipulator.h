/*
 * Copyright 2003, Heikki Suhonen
 * Distributed under the terms of the MIT License.
 *
 * Authors:
 * 		Heikki Suhonen <heikki.suhonen@gmail.com>
 *
 */
#ifndef _AHE_MANIPULATOR_H
#define _AHE_MANIPULATOR_H

#include "FlexBitmap.h"
#include "Manipulator.h"


class AHEManipulator : public Manipulator {
	FlexBitmap*	target_bitmap;
	Selection*	selection;

public:
				AHEManipulator(FlexBitmap*);

	FlexBitmap*	ManipulateBitmap(FlexBitmap*, BStatusBar*);
	const char*	ReturnHelpString();
	const char*	ReturnName();

	void		SetSelection(Selection* new_selection)
					{ selection = new_selection; };
};

#endif	// _AHE_MANIPULATOR_H



