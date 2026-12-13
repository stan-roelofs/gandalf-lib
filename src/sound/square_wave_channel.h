#ifndef __GANDALF_SOUND_SQUARE_WAVE_CHANNEL_H
#define __GANDALF_SOUND_SQUARE_WAVE_CHANNEL_H

#include <gandalf/sound/sound_channel.h>

#include "frequency_sweep_unit.h"
#include "length_counter.h"
#include "volume_envelope.h"

namespace gandalf
{
    class SquareWaveChannel: public SoundChannel
    {
    public:
        SquareWaveChannel(FrameSequencer& frame_sequencer, bool has_frequency_sweep_unit);
        ~SquareWaveChannel();

        void Serialize(std::ostream& os) const override;
        void Deserialize(std::istream& is, std::uint16_t version) override;

        byte GetRegister(int index) const override;
        void SetRegister(int index, byte value) override;

        void Tick() override;
        gandalf::byte GetSample() const override;

    protected:
        virtual void Trigger();
        virtual word GetFrequency() const;

        byte pattern_duty_;
        byte duty_counter_;

        byte frequency_low_;
        byte frequency_high_;

        word timer_;
        byte last_output_;

        std::shared_ptr<LengthCounter> length_counter_;
        std::shared_ptr<VolumeEnvelope> volume_envelope_;
        std::shared_ptr<FrequencySweepUnit> frequency_sweep_unit_;
    };
} // namespace gandalf

#endif