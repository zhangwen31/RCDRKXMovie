//
//  RCDRKXMovieDecoder.h
//  RCDRKXMovie
//
//  Created by Kolyvan on 15.10.12.
//  Copyright (c) 2012 Konstantin Boukreev . All rights reserved.
//
//  https://github.com/kolyvan/RCDRKXMovie
//  this file is part of RCDRKXMovie
//  RCDRKXMovie is licenced under the LGPL v3, see lgpl-3.0.txt

#import <Foundation/Foundation.h>
#import <CoreGraphics/CoreGraphics.h>
#import <UIKit/UIKit.h>

extern NSString * RCDRKXMovieErrorDomain;

typedef enum {
    
    RCDRKXMovieErrorNone,
    RCDRKXMovieErrorOpenFile,
    RCDRKXMovieErrorStreamInfoNotFound,
    RCDRKXMovieErrorStreamNotFound,
    RCDRKXMovieErrorCodecNotFound,
    RCDRKXMovieErrorOpenCodec,
    RCDRKXMovieErrorAllocateFrame,
    RCDRKXMovieErroSetupScaler,
    RCDRKXMovieErroReSampler,
    RCDRKXMovieErroUnsupported,
    
} RCDRKXMovieError;

typedef enum {
    
    RCDRKXMovieFrameTypeAudio,
    RCDRKXMovieFrameTypeVideo,
    RCDRKXMovieFrameTypeArtwork,
    RCDRKXMovieFrameTypeSubtitle,
    
} RCDRKXMovieFrameType;

typedef enum {
        
    RCDRKXVideoFrameFormatRGB,
    RCDRKXVideoFrameFormatYUV,
    
} RCDRKXVideoFrameFormat;

@interface RCDRKXMovieFrame : NSObject
@property (readonly, nonatomic) RCDRKXMovieFrameType type;
@property (nonatomic) CGFloat position;
@property (assign, nonatomic) CGFloat duration;
@end

@interface RCDRKXAudioFrame : RCDRKXMovieFrame
@property (nonatomic, strong) NSData *samples;
@end

@interface RCDRKXVideoFrame : RCDRKXMovieFrame
@property (readonly, nonatomic) RCDRKXVideoFrameFormat format;
@property (assign, nonatomic) NSUInteger width;
@property (assign, nonatomic) NSUInteger height;
@end

@interface RCDRKXVideoFrameRGB : RCDRKXVideoFrame
@property (assign, nonatomic) NSUInteger linesize;
@property (nonatomic, strong) NSData *rgb;
@property (nonatomic) BOOL hasAlpha;

- (UIImage *) asImage;
@end

@interface RCDRKXVideoFrameYUV : RCDRKXVideoFrame
@property (readonly, nonatomic, strong) NSData *luma;
@property (readonly, nonatomic, strong) NSData *chromaB;
@property (readonly, nonatomic, strong) NSData *chromaR;
@end

@interface RCDRKXArtworkFrame : RCDRKXMovieFrame
@property (readonly, nonatomic, strong) NSData *picture;
- (UIImage *) asImage;
@end

@interface RCDRKXSubtitleFrame : RCDRKXMovieFrame
@property (readonly, nonatomic, strong) NSString *text;
@end

typedef BOOL(^RCDRKXMovieDecoderInterruptCallback)(void);

@interface RCDRKXMovieDecoder : NSObject

@property (readonly, nonatomic, strong) NSString *path;
@property (readonly, nonatomic) BOOL isEOF;
@property (readwrite,nonatomic) CGFloat position;
@property (readonly, nonatomic) CGFloat duration;
@property (readonly, nonatomic) CGFloat fps;
@property (readonly, nonatomic) CGFloat sampleRate;
@property (readonly, nonatomic) NSUInteger frameWidth;
@property (readonly, nonatomic) NSUInteger frameHeight;
@property (readonly, nonatomic) NSUInteger audioStreamsCount;
@property (readwrite,nonatomic) NSInteger selectedAudioStream;
@property (readonly, nonatomic) NSUInteger subtitleStreamsCount;
@property (readwrite,nonatomic) NSInteger selectedSubtitleStream;
@property (readonly, nonatomic) BOOL validVideo;
@property (readonly, nonatomic) BOOL validAudio;
@property (readonly, nonatomic) BOOL validSubtitles;
@property (readonly, nonatomic, strong) NSDictionary *info;
@property (readonly, nonatomic, strong) NSString *videoStreamFormatName;
@property (readonly, nonatomic) BOOL isNetwork;
@property (readonly, nonatomic) CGFloat startTime;
@property (readwrite, nonatomic) BOOL disableDeinterlacing;
@property (readwrite, nonatomic, strong) RCDRKXMovieDecoderInterruptCallback interruptCallback;

+ (id) movieDecoderWithContentPath: (NSString *) path
                             error: (NSError **) perror;

- (BOOL) openFile: (NSString *) path
            error: (NSError **) perror;

-(void) closeFile;

- (BOOL) setupVideoFrameFormat: (RCDRKXVideoFrameFormat) format;

- (NSArray *) decodeFrames: (CGFloat) minDuration;

@end

@interface RCDRKXMovieSubtitleASSParser : NSObject

+ (NSArray *) parseEvents: (NSString *) events;
+ (NSArray *) parseDialogue: (NSString *) dialogue
                  numFields: (NSUInteger) numFields;
+ (NSString *) removeCommandsFromEventText: (NSString *) text;

@end
