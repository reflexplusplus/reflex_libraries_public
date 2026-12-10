#pragma once

#include "pattern.h"




//
//declarations

namespace AudioPlayer
{

	class Component;	//controller component, does not create pins

}




//
//Component

class AudioPlayer::Component : public Netx::Component
{
public:

	REFLEX_OBJECT(Component, Netx::Component);

	static constexpr Netx::ClassID kClassID = K32("AudioPlayer");

	struct PlayState
	{
		Key32 pattern = kNullKey;
		UInt32 position = 0; // Pattern-relative ticks
	};



	//lifetime

	[[nodiscard]] static Unretained <Component> Create(Netx::ClassID class_id = kClassID);



	// content

	virtual void UnsetPattern(Key32 id) = 0;

	// A pattern instance can occupy one slot at a time. Assignments of an installed instance are ignored.
	virtual void SetPattern(Key32 id, WillRetain <Pattern> pattern) = 0;

	virtual Reference <Object> BeginPatternTransaction(Key32 id, WString::View description) = 0;

	virtual Array <Key32> GetPatterns() const = 0;

	virtual Pattern * QueryPattern(Key32 id) = 0;

	// transport and selection

	// Song mode selects by clock source. Pattern mode uses the selected pattern. Both wrap at the pattern length.
	virtual void SetSongMode(bool enabled) = 0;

	virtual bool IsSongMode() const = 0;


	virtual void Enable(bool enabled) = 0;

	virtual bool Enabled() const = 0;


	virtual void SetCurrentPattern(Key32 id) = 0;

	virtual Key32 GetCurrentPattern() const = 0;


	virtual AlreadyRetained <Netx::ParameterSet> GetParameters() const = 0;



	//info

	Netx::ObservedValue <PlayState> playstate;



protected:

	Component(Netx::ClassID class_id);

};
