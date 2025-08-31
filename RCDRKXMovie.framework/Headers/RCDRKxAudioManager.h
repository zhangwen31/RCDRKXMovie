//
//  RCDRKXAudioManager.h
//  RCDRKXMovie
//
//  Created by Kolyvan on 23.10.12.
//  Copyright (c) 2012 Konstantin Boukreev . All rights reserved.
//
//  https://github.com/kolyvan/RCDRKXMovie
//  this file is part of RCDRKXMovie
//  RCDRKXMovie is licenced under the LGPL v3, see lgpl-3.0.txt


#import <CoreFoundation/CoreFoundation.h>

typedef void (^RCDRKXAudioManagerOutputBlock)(float *data, UInt32 numFrames, UInt32 numChannels);

@protocol RCDRKXAudioManager <NSObject>

@property (readonly) UInt32             numOutputChannels;
@property (readonly) Float64            samplingRate;
@property (readonly) UInt32             numBytesPerSample;
@property (readonly) Float32            outputVolume;
@property (readonly) BOOL               playing;
@property (readonly, strong) NSString   *audioRoute;

@property (readwrite, copy) RCDRKXAudioManagerOutputBlock outputBlock;

- (BOOL) activateAudioSession;
- (void) deactivateAudioSession;
- (BOOL) play;
- (void) pause;

@end

@interface RCDRKXAudioManager : NSObject
+ (id<RCDRKXAudioManager>) audioManager;
@end
