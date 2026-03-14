all: linux linux_debug android android_debug

linux:
	scons platform=linux target=template_release

linux_debug:
	scons platform=linux target=template_debug

android:
	ANDROID_HOME=$(HOME)/Android \
	scons platform=android arch=arm64 target=template_release -j15

android_debug:
	ANDROID_HOME=$(HOME)/Android \
	scons platform=android arch=arm64 target=template_debug -j15

clean:
	rm build/*
	rm project/bin/*.so

clear: clean