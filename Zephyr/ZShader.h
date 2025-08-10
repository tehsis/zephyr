#pragma once
#include <string>

class ZShader
{
public:
	int ID;

	ZShader(const char* vertexPath, const char* fragmentPath);
	~ZShader();
	void Use() const;
	void SetBool(const std::string &name, bool value) const;
	void SetInt(const std::string &name, int value) const;
	void SetFloat(const std::string &name, float value) const;
};

