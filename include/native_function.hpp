#pragma once
#include <chrono>
#include "lox_callable.hpp"
#include "token.hpp"



class NativeClock : public LoxCallable
{
public:
	inline String toString() override { return "<nfun clock>"; };

	int arity() override {return 0;}

	LoxObject call(Interpreter& interpreter, const std::vector<LoxObject>& arguments) override
	{
		auto now = std::chrono::system_clock::now();
		auto duration = now.time_since_epoch();
		double seconds = std::chrono::duration<double>(duration).count();

		return seconds;
	}
};


class HeapSize : public LoxCallable
{
public:
	inline String toString() override { return "<nfun heapSize>"; };

	int arity() override;
	LoxObject call(Interpreter& interpreter, const std::vector<LoxObject>& arguments) override;
};


class DumpAllEnv : public LoxCallable
{
public:
	inline String toString() override { return "<nfun dumpAllEnv>"; };

	int arity() override;
	LoxObject call(Interpreter& interpreter, const std::vector<LoxObject>& arguments) override;
};