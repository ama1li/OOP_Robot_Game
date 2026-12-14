#ifndef REPLAY_OUTPUT_H_
#define REPLAY_OUTPUT_H_

#include <streambuf>
#include <string>

class ReplayOutput : public std::streambuf {
public:
	ReplayOutput(std::streambuf* target, bool hidden) : target_(target), hidden_(hidden) {
	}
	void Show() {
		if (!hidden_) {
			return;
		}
		hidden_ = false;
		target_->sputn(frame_.data(), frame_.size());
		frame_.clear();
	}
	void BeginFrame() {
		if (hidden_) {
			frame_.clear();
		}
	}
protected:
	int_type overflow(int_type value) override {
		if (traits_type::eq_int_type(value, traits_type::eof())) {
			return traits_type::not_eof(value);
		}
		if (!hidden_) {
			return target_->sputc(traits_type::to_char_type(value));
		}
		if (frame_.size() < 65536) {
			frame_ += traits_type::to_char_type(value);
		}
		return value;
	}
	int sync() override {
		return hidden_ ? 0 : target_->pubsync();
	}
private:
	std::streambuf* target_;
	bool hidden_;
	std::string frame_;
};

#endif
