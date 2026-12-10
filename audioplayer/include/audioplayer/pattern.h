#pragma once

#include "module.h"




namespace AudioPlayer
{

	struct TimelinePoint;	//provisional

	class SourceTimeline;	//provisional

	class Pattern;


	WString::View GetName(const Pattern & pattern);
	bool IsTempoSynced(const Pattern & pattern);
	Key32 GetStretchEngine(const Pattern & pattern);
	Float64 GetBeatSyncFit(const Pattern & pattern);

	Float32 GetSourceLengthBeats(const Pattern & pattern, Float64 fallback_bps);	// Uses stored or embedded source beats, then falls back to measuring at fallback_bps.

}




//
//TimelinePoint

struct AudioPlayer::TimelinePoint
{
	TimelinePoint(Float64 position, Float64 bps) : sample_position(position), source_bps(bps) {}

	Float64 sample_position;
	Float64 source_bps; // Finite and positive.
};




//
//SourceTimeline 

class AudioPlayer::SourceTimeline : public Object
{
public:

	REFLEX_OBJECT(SourceTimeline, Object);

	static SourceTimeline & null;

	struct TempoEvent
	{
		UInt32 position = 0;
		Float64 bps = 1.0;
	};

	[[nodiscard]] static Unretained <SourceTimeline> CreateLinear(Float64 sample_rate, UInt32 ppq, Float64 source_bps);
	// Event ticks must be strictly increasing. The first tempo also applies before its event.
	[[nodiscard]] static Unretained <SourceTimeline> CreateTempoMap(Float64 sample_rate, UInt32 ppq, ArrayView <TempoEvent> events, Float64 offset_seconds = 0.0);

	virtual TimelinePoint Lookup(UInt32 song_position) const = 0;
	TimelinePoint LookupFitted(UInt32 pattern_tick, Float64 fit, Float64 sample_rate, UInt32 ppq) const;
	virtual Float64 GetMaxBps() const = 0;
};




//
//Pattern

class AudioPlayer::Pattern : public Data::PropertySet
{
public:
	REFLEX_OBJECT(Pattern, Data::PropertySet);

	static Pattern & null;

	static constexpr Key32 kSample = K32("sample");
	static constexpr Key32 kName = K32("name");

	static constexpr Key32 kTempoSync = K32("tempo_sync");
	static constexpr Key32 kStretchEngine = K32("stretch_engine");
	static constexpr Key32 kStretchEngineClassic = K32("classic");
	static constexpr Key32 kStretchEngineVTime = K32("vtime");
	static constexpr Key32 kDefaultStretchEngine = kStretchEngineVTime;
	static constexpr Key32 kPhaseLock = K32("phase_lock");

	static constexpr Key32 kRegion = K32("region");
	// Positive, finite clip duration in beats. Invalid assignments are ignored.
	static constexpr Key32 kLengthBeats = K32("length_beats");
	// Beat count of the whole source sample, independent of the trim.
	static constexpr Key32 kSourceBeats = K32("source_beats");
	static constexpr Key32 kGain = K32("gain");
	static constexpr Key32 kPan = K32("pan");
	static constexpr Key32 kQuality = K32("quality");
	static constexpr Key32 kPitch = K32("pitch");
	static constexpr Key32 kSpeed = K32("speed");
	static constexpr Key32 kFit = K32("fit");
	// Repeat the trimmed source within one pass of the clip.
	static constexpr Key32 kLoop = K32("loop");
	static constexpr bool kDefaultLoop = true;
	// Runtime attachment; omitted from persistent pattern state.
	static constexpr Key32 kSourceTimeline = K32("source_timeline");
	// Runtime track tempo map for unsynced seeks. Tick zero is the clip start, and positions are in source sample frames.
	static constexpr Key32 kTrackTimeline = K32("track_timeline");

	[[nodiscard]] static Unretained <Pattern> Create();

	virtual ConstTRef <DSP::Sample> GetSample() const = 0;
	virtual Pair <UInt> GetRegion() const = 0;

	virtual void Serialize(Data::Archive & stream, File::ResourcePool::Lock & lock) const = 0;
	virtual bool Deserialize(Data::Archive::View & stream, File::ResourcePool::Lock & lock) = 0;


protected:
	Pattern() = default;
};




//
//impl

inline WString::View AudioPlayer::GetName(const Pattern & pattern)
{
	return Data::GetWString(pattern, Pattern::kName);
}

inline bool AudioPlayer::IsTempoSynced(const Pattern & pattern)
{
	return Data::GetBool(pattern, Pattern::kTempoSync, true);
}

inline Key32 AudioPlayer::GetStretchEngine(const Pattern & pattern)
{
	return Data::GetKey32(pattern, Pattern::kStretchEngine, Pattern::kDefaultStretchEngine);
}

inline Float64 AudioPlayer::GetBeatSyncFit(const Pattern & pattern)
{
	return Clip(Float64(Data::GetFloat32(pattern, Pattern::kFit, 1.0f)), 0.0001, 1.0);
}

inline Float32 AudioPlayer::GetSourceLengthBeats(const Pattern & pattern, Float64 fallback_bps)
{
	const auto sample = pattern.GetSample();
	const auto frames = pattern.GetRegion().b;
	if (!sample || !frames) return 0.0f;

	const auto embedded_beats = DSP::GetSampleMetadata(*sample, DSP::Sample::kBeats).fvalue;
	const auto beats = Data::GetFloat32(pattern, Pattern::kSourceBeats, embedded_beats);
	if (beats > 0.0f && std::isfinite(beats)) return Float32(Float64(beats) * frames / sample->length);

	REFLEX_ASSERT(fallback_bps > 0.0 && std::isfinite(fallback_bps));
	return Float32(DSP::bps2beats(sample->samplerate, frames, fallback_bps));
}
