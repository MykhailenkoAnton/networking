#pragma once

class network
{
public:
	network() { init(); }
	~network() { deinit(); }

private:
	void init();
	void deinit();
};