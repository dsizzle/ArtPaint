/*
 * Copyright 2003, Heikki Suhonen
 * Distributed under the terms of the MIT License.
 *
 * Authors:
 * 		Heikki Suhonen <heikki.suhonen@gmail.com>
 *
 */
#ifndef COLOR_BALANCE_H
#define COLOR_BALANCE_H


#include "FlexBitmap.h"
#include "ManipulatorSettings.h"
#include "WindowGUIManipulator.h"


class BSlider;


class ColorBalanceManipulatorSettings : public ManipulatorSettings {
public:
	ColorBalanceManipulatorSettings()
		: ManipulatorSettings() {
		red_difference = 0;
		blue_difference = 0;
		green_difference = 0;
	}

	ColorBalanceManipulatorSettings(ColorBalanceManipulatorSettings *s)
		: ManipulatorSettings() {
		red_difference = s->red_difference;
		blue_difference = s->blue_difference;
		green_difference = s->green_difference;
	}

	ColorBalanceManipulatorSettings& operator=(const ColorBalanceManipulatorSettings& s) {
		red_difference = s.red_difference;
		blue_difference = s.blue_difference;
		green_difference = s.green_difference;
		return *this;
	}

	bool operator==(ColorBalanceManipulatorSettings s) {
		return ((red_difference == s.red_difference)
			&& (blue_difference == s.blue_difference)
			&& (green_difference == s.green_difference));
	}

	int32	red_difference;
	int32	blue_difference;
	int32	green_difference;
};


class ColorBalanceManipulatorView;


class ColorBalanceManipulator : public WindowGUIManipulator {
		FlexBitmap* preview_bitmap;
		FlexBitmap* copy_of_the_preview_bitmap;


		ColorBalanceManipulatorSettings	settings;
		ColorBalanceManipulatorSettings	previous_settings;

		ColorBalanceManipulatorView*	config_view;

		int32	lowest_allowed_quality;
		int32	last_used_quality;

		Selection*	selection;

public:
			ColorBalanceManipulator(FlexBitmap*);
			~ColorBalanceManipulator();

	int32		PreviewBitmap(bool full_quality = FALSE, BRegion* = NULL);
	FlexBitmap*	ManipulateBitmap(ManipulatorSettings*, FlexBitmap*, BStatusBar*);
	void		Reset();
	void		SetPreviewBitmap(FlexBitmap*);
	const char*	ReturnHelpString();
	const char*	ReturnName();

	ManipulatorSettings*	ReturnSettings();
	BView*		MakeConfigurationView(const BMessenger& target);

	void		ChangeSettings(ManipulatorSettings*);
	void		SetSelection(Selection* new_selection)
				{ selection = new_selection; };
};


class ColorBalanceManipulatorView : public WindowGUIManipulatorView {
	ColorBalanceManipulator	*manipulator;
	BMessenger				*target;

	BSlider					*red_slider;
	BSlider					*blue_slider;
	BSlider					*green_slider;

	ColorBalanceManipulatorSettings	settings;

	bool					preview_started;
public:
			ColorBalanceManipulatorView(BRect, ColorBalanceManipulator*, const BMessenger& target);
			~ColorBalanceManipulatorView();

	void	AttachedToWindow();
	void	MessageReceived(BMessage*);

	void	ChangeSettings(ColorBalanceManipulatorSettings);
};
#endif
