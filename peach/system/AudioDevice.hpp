#pragma once

namespace peach::system::AudioDevice {
	void open();

	void close();

	bool isReady();

	void setMasterVolume(float volume);

	float getMasterVolume();
}
