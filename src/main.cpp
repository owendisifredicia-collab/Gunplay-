#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>

#include <aml-psdk/game_sa/audio/AEAudioEntity.h>
#include <atomic>
#include <algorithm>
#include <cstdint>

MYMODCFG(net.owendisifredicia.gunplay, Gunplay Audio Enhancer, 0.1, Owen)
NEEDGAME(com.rockstargames.gtasa)

namespace
{
    constexpr const char* kGunFireSymbol =
        "_ZN20CAEWeaponAudioEntity13PlayGunSoundsEP9CPhysicalsssssifff";

    bool g_enabled = true;
    float g_pitchMultiplier = 0.985f;
    float g_pitchVariation = 0.012f;
    std::atomic<uint32_t> g_shotCounter{0};

    float ClampFloat(float value, float low, float high)
    {
        return std::max(low, std::min(value, high));
    }

    // Stable, inexpensive per-shot variation; no RNG dependency.
    float ShotPitchJitter()
    {
        uint32_t x = g_shotCounter.fetch_add(1, std::memory_order_relaxed) + 1;
        x ^= x >> 16;
        x *= 0x7feb352dU;
        x ^= x >> 15;
        x *= 0x846ca68bU;
        x ^= x >> 16;
        const float unit = static_cast<float>(x & 0x00FFFFFFU) / 16777215.0f;
        return (unit * 2.0f - 1.0f) * g_pitchVariation;
    }
}

// Retains GTA's native samples, spatial attenuation, far/echo layers and priorities.
// Only the pitch of firearm report layers is adjusted.
DECL_HOOKv(PlayGunSounds,
    CAEWeaponAudioEntity* self,
    CPhysical* physical,
    i16 emptySfxId,
    i16 farSfxId,
    i16 highPitchSfxId,
    i16 lowPitchSfxId,
    i16 echoSfxId,
    i32 audioEventId,
    float volumeChange,
    float speed1,
    float speed2)
{
    if (g_enabled && (audioEventId == 145 || (audioEventId >= 150 && audioEventId <= 152)))
    {
        const float pitch = ClampFloat(g_pitchMultiplier + ShotPitchJitter(), 0.85f, 1.15f);
        speed1 *= pitch;
        speed2 *= pitch;
    }

    PlayGunSounds(self, physical, emptySfxId, farSfxId, highPitchSfxId,
                  lowPitchSfxId, echoSfxId, audioEventId,
                  volumeChange, speed1, speed2);
}

ON_MOD_LOAD()
{
    logger->SetTag("Gunplay");
    g_enabled = cfg->GetBool("Enabled", true, "Gunplay");
    g_pitchMultiplier = ClampFloat(cfg->GetFloat("PitchMultiplier", 0.985f, "Gunplay"), 0.85f, 1.15f);
    g_pitchVariation = ClampFloat(cfg->GetFloat("PitchVariation", 0.012f, "Gunplay"), 0.0f, 0.05f);
    cfg->Save();

    void* gameHandle = aml->GetLibHandle("libGTASA.so");
    if (!gameHandle)
    {
        logger->Error("libGTASA.so handle unavailable; hook not installed.");
        return;
    }

    void* target = aml->GetSym(gameHandle, kGunFireSymbol);
    if (!target)
    {
        logger->Error("PlayGunSounds symbol not found; unsupported game build.");
        return;
    }

    HOOKSYM(PlayGunSounds, gameHandle, kGunFireSymbol);
    logger->Info("Loaded. Enabled=%d Pitch=%.3f Variation=%.3f",
                 g_enabled ? 1 : 0, g_pitchMultiplier, g_pitchVariation);
}
