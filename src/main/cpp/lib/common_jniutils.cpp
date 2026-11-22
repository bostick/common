// Copyright (C) 2026 by Brenton Bostick
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of this software and
// associated documentation files (the "Software"), to deal in the Software without restriction,
// including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
// and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do
// so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all copies or substantial
// portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
// FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS
// OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
// WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
// CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

#include "common/common_jniutils.h"

#include "common/abort.h"
#include "common/assert.h"
#include "common/common_jnicache.h"
#include "common/logging.h"
#include "common/status.h"


#define TAG "common_jniutils"


jobject createStatusObject(JNIEnv *env, Status status) {
//    LOG_ENTRY_EXIT;

    jobject jstatus; // NOLINT(*-init-variables)
    ABORT_ON_EXCEPTION_OR_NULL(jstatus = env->CallStaticObjectMethod(Status_class, Status_fromByte_method, static_cast<jbyte>(status)));

    //
    // jstatus is explicitly NOT scoped, jstatus is returned and the caller must manage jstatus
    //

    return jstatus;
}


ScopedJniString::ScopedJniString(JNIEnv *env, jstring jstr) :
    env(env),
    jstr(jstr) {
//    LOG_ENTRY_EXIT;

    ASSERT(jstr != nullptr);

    ABORT_ON_NULL(str = env->GetStringUTFChars(jstr, nullptr));
}

ScopedJniString::~ScopedJniString() {
//    LOG_ENTRY_EXIT;

    if (str == nullptr) {
        return;
    }

    env->ReleaseStringUTFChars(jstr, str);
}

const char *ScopedJniString::get() {
    return str;
}


ScopedJniEnv::ScopedJniEnv(JavaVM *jvm) :
    jvm(jvm),
    env(),
    getEnvRet(jvm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6)) {
//    LOG_ENTRY_EXIT;

    ASSERT(getEnvRet != JNI_EVERSION);

    if (getEnvRet == JNI_OK) {
        return;
    }

    ASSERT(getEnvRet == JNI_EDETACHED);

    jint res; // NOLINT(*-init-variables)
    if (res = jvm->AttachCurrentThread(&env, nullptr); res != JNI_OK) {
        ABORT("Error calling AttachCurrentThread: %d", res);
    }
}

ScopedJniEnv::~ScopedJniEnv() {
//    LOG_ENTRY_EXIT;

    if (getEnvRet != JNI_EDETACHED) {
        return;
    }

    jint res; // NOLINT(*-init-variables)
    if (res = jvm->DetachCurrentThread(); res != JNI_OK) {
        ABORT("Error calling DetachCurrentThread: %d", res);
    }
}

JNIEnv *ScopedJniEnv::get() {
    return env;
}


ScopedJniPrimitiveArrayCritical::ScopedJniPrimitiveArrayCritical(JNIEnv *env, jarray jarr) :
    env(env),
    jarr(jarr) {
//    LOG_ENTRY_EXIT;

    ABORT_ON_NULL(data = env->GetPrimitiveArrayCritical(jarr, nullptr));
}

ScopedJniPrimitiveArrayCritical::~ScopedJniPrimitiveArrayCritical() {
//    LOG_ENTRY_EXIT;

    env->ReleasePrimitiveArrayCritical(jarr, data, 0);
}

void *ScopedJniPrimitiveArrayCritical::get() {
    return data;
}


ScopedJniByteArray::ScopedJniByteArray(JNIEnv *env, jbyteArray jarr) :
    env(env),
    jarr(jarr) {
//    LOG_ENTRY_EXIT;

    ABORT_ON_NULL(data = env->GetByteArrayElements(jarr, nullptr));
}

ScopedJniByteArray::~ScopedJniByteArray() {
//    LOG_ENTRY_EXIT;

    env->ReleaseByteArrayElements(jarr, data, 0);
}

const jbyte *ScopedJniByteArray::get() {
    return data;
}


ScopedLocalRef::ScopedLocalRef(JNIEnv *env, jobject jobj) :
        env(env),
        jobj(jobj) {
//    LOG_ENTRY_EXIT;
}

ScopedLocalRef::~ScopedLocalRef() {
//    LOG_ENTRY_EXIT;

    env->DeleteLocalRef(jobj);
}
















