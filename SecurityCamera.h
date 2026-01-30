#pragma once
#include<iostream>
#include<vector>
#include "Device.h"
#include"EnumPowerType.h"
#include "EnumCameraQuality.h"
#include"MenuDisplay.h"
#include "inputValidation.h"

using namespace std;

class SecurityCamera : public Device
{
private:
	CameraQuality cameraQuality;
	PowerType power;

	const vector<string> POWER_TYPES = { " Mains Powered", "Battery", "Battery + Solar" };
	const vector<string> CAMERA_QUALITIES = { "HD 720p", "Full HD 1080p", "Ultra HD 4K" };

public:

	// Constructor: Initializes a SecurityCamera with ID, name, manufacturer, quality, and power type
	SecurityCamera(int deviceId, const string& deviceName, const string& deviceManufacturer, const string& roomName, CameraQuality quality, PowerType powerType);

	~SecurityCamera() override = default;  

	// InteractionEvent method to simulate viewing the camera
	void InteractionEvent();

	// Overrides ViewInfo method to display SecurityCamera specific details
	void ViewInfo() const override;

	// Changes the camera quality 
	void SetCameraQuality();

	// Changes the power type of the camera 
	void SetPowerType();

	// Returns the camera quality
	virtual CameraQuality GetCameraQuality() const override;

	// Returns the camera quality
	virtual PowerType GetCameraPowerType() const override;

};



