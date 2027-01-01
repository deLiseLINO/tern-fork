// The native side of StencilActivity for ImeReplayTest: nativeEdit hands each
// edit to the test's simulated native field (ImeReplayTest.edit) instead of
// the app's queue, and nativePicture each picture to ImeReplayTest.picture.
#include <jni.h>

JNIEXPORT void JNICALL Java_so_stencil_platform_StencilActivity_nativeEdit(
		JNIEnv *env, jclass activity, jlong generation, jlong seq, jint kind, jstring text,
		jint start, jint end) {
	(void)activity;
	jclass test = (*env)->FindClass(env, "so/stencil/platform/ImeReplayTest");
	if (test == NULL) {
		return;
	}
	jmethodID edit =
			(*env)->GetStaticMethodID(env, test, "edit", "(JJILjava/lang/String;II)V");
	if (edit != NULL) {
		(*env)->CallStaticVoidMethod(env, test, edit, generation, seq, kind, text, start, end);
	}
	(*env)->DeleteLocalRef(env, test);
}

JNIEXPORT void JNICALL Java_so_stencil_platform_StencilActivity_nativePicture(
		JNIEnv *env, jclass activity, jlong generation, jlong seq, jbyteArray bytes) {
	(void)activity;
	jclass test = (*env)->FindClass(env, "so/stencil/platform/ImeReplayTest");
	if (test == NULL) {
		return;
	}
	jmethodID picture = (*env)->GetStaticMethodID(env, test, "picture", "(JJ[B)V");
	if (picture != NULL) {
		(*env)->CallStaticVoidMethod(env, test, picture, generation, seq, bytes);
	}
	(*env)->DeleteLocalRef(env, test);
}

// Every picture the test inserts is of a type programs read.
JNIEXPORT jstring JNICALL Java_so_stencil_platform_StencilActivity_nativePictureType(
		JNIEnv *env, jclass activity, jbyteArray bytes) {
	(void)activity;
	(void)bytes;
	return (*env)->NewStringUTF(env, "image/png");
}
