#include "helpers/test_helpers.h"
#include <PluginProcessor.h>
#include <catch2/catch_test_macros.hpp>

TEST_CASE ("one is equal to one", "[dummy]")
{
    REQUIRE (1 == 1);
}

TEST_CASE ("Plugin instance", "[instance]")
{
    DUMUMUB003AudioProcessor testPlugin;

    SECTION ("has a name")
    {
        CHECK (testPlugin.getName().isNotEmpty());
    }
}

// Regression: FL Studio restores state before the first prepareToPlay.
// The drawn wavetable must survive that order, not be reset to a sine.
TEST_CASE ("Restored wavetable survives first prepareToPlay", "[state]")
{
    juce::MemoryBlock saved;
    {
        DUMUMUB003AudioProcessor source;
        for (int i = 0; i < 1024; ++i)
        {
            source.setWaveTableL (i, 0.5f);
            source.setWaveTableR (i, -0.25f);
        }
        source.getStateInformation (saved);
    }

    DUMUMUB003AudioProcessor restored;
    restored.setStateInformation (saved.getData(), (int) saved.getSize());
    restored.prepareToPlay (44100.0, 512);

    auto l = restored.getWaveTableL();
    auto r = restored.getWaveTableR();
    for (int i = 0; i < 1024; ++i)
    {
        REQUIRE (l[(size_t) i] == 0.5f);
        REQUIRE (r[(size_t) i] == -0.25f);
    }
}
