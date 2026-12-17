#include "peach/system/AudioDevice.hpp"

#include "raylib.h"

namespace peach::system::AudioDevice {
	void open() {
		InitAudioDevice();
	}

	void close() {
		CloseAudioDevice();
	}

	bool isReady() {
		return IsAudioDeviceReady();
	}

	void setMasterVolume(const float volume) {
		SetMasterVolume(volume);
	}

	float getMasterVolume() {
		return GetMasterVolume();
	}
}
