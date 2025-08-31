//
//  RCDRKXLogger.h
//  RCDRKXMovie
//
//  Created by Mathieu Godart on 01/05/2014.
//
//

#ifndef RCDRKXLogger_h
#define RCDRKXLogger_h

//#define DUMP_AUDIO_DATA

#ifdef DEBUG
#ifdef USE_NSLOGGER

#import "NSLogger.h"
#define LoggerStream(level, ...)   LogMessageF(__FILE__, __LINE__, __FUNCTION__, @"Stream", level, __VA_ARGS__)
#define LoggerVideo(level, ...)    LogMessageF(__FILE__, __LINE__, __FUNCTION__, @"Video",  level, __VA_ARGS__)
#define LoggerAudio(level, ...)    LogMessageF(__FILE__, __LINE__, __FUNCTION__, @"Audio",  level, __VA_ARGS__)

#else

#define LoggerStream(level, ...)   NSLog(__VA_ARGS__)
#define LoggerVideo(level, ...)    NSLog(__VA_ARGS__)
#define LoggerAudio(level, ...)    NSLog(__VA_ARGS__)

#endif
#else

#define LoggerStream(...)          NSLog(__VA_ARGS__)
#define LoggerVideo(...)           NSLog(__VA_ARGS__)
#define LoggerAudio(...)           NSLog(__VA_ARGS__)

#endif

#endif
