#pragma once

#include "component.h"
#include "netx_bootstrap/ui.h"
#include "dsp/ui/sampledisplay.h"




//
// declarations

namespace AudioPlayer
{
	class PatternView;

	class PatternPropertiesView;

}




//
// PatternView

class AudioPlayer::PatternView : public Netx::Detail::ComponentView
{
public:

	REFLEX_OBJECT(PatternView, Netx::Detail::ComponentView);

	enum HeaderSide
	{
		kHeaderLeft,
		kHeaderRight
	};

	struct SourceTiming
	{
		Float32 beats = 0.0f; // Whole-sample beat count, or zero when unknown.
		Pair <UInt> region = {};
	};

	struct Host
	{
		Function <SourceTiming(const DSP::Sample &)> read_source;
		Function <Float64()> get_track_bps;
		Function <void(UInt32)> seek;
	};

	// lifetime

	[[nodiscard]] static Unretained <PatternView> Create(Component & player, Host host);


	virtual void SetPattern(Key32 id) = 0;

	virtual Key32 GetPattern() const = 0;


	// display

	virtual AlreadyRetained <DSP::SampleDisplay> GetSampleDisplay() = 0;
	
	virtual AlreadyRetained <GLX::Object> GetHeaderClientArea(HeaderSide side) = 0;


	const AlreadyRetained <Component> player;


protected:

	PatternView(Component & player);

};



class AudioPlayer::PatternPropertiesView : public Netx::Detail::ComponentView
{
public:

	REFLEX_OBJECT(PatternPropertiesView, Netx::Detail::ComponentView);

	// Supplies the current track tempo for estimating Fill when there is no track tempo map.
	[[nodiscard]] static Unretained <PatternPropertiesView> Create(Component & player, Function<Float64()> get_track_bps);

	virtual void SetPattern(Key32 id) = 0;

protected:

	using ComponentView::ComponentView;
};
