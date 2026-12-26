//
//  METranscoder.h
//  movencoder2
//
//  Created by Takashi Mochizuki on 2018/11/03.
//
//  Copyright (C) 2018-2026 MyCometG3
//  SPDX-License-Identifier: GPL-2.0-or-later
//

#ifndef METranscoder_h
#define METranscoder_h

#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>
#import <VideoToolbox/VideoToolbox.h>
#import <CoreAudio/CoreAudioTypes.h>

@class MEManager;
@class MEInput;
@class MEOutput;
@class MEAudioConverter;

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

extern NSString* const kLPCMDepthKey;       // NSNumber of int
extern NSString* const kAudioKbpsKey;       // NSNumber of float
extern NSString* const kVideoKbpsKey;       // NSNumber of float
extern NSString* const kCopyFieldKey;       // NSNumber of BOOL
extern NSString* const kCopyNCLCKey;        // NSNumber of BOOL
extern NSString* const kCopyOtherMediaKey;  // NSNumber of BOOL
extern NSString* const kVideoEncodeKey;     // NSNumber of BOOL
extern NSString* const kAudioEncodeKey;     // NSNumber of BOOL
extern NSString* const kVideoCodecKey;      // NSString representation of OSType
extern NSString* const kAudioCodecKey;      // NSString representation of OSType
extern NSString* const kAudioChannelLayoutTagKey; // NSNumber of uint32_t
extern NSString* const kAudioVolumeKey;        // NSNumber of float (dB)

typedef void (^progress_block_t)(NSDictionary* _Nonnull);

NS_ASSUME_NONNULL_END

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

@interface METranscoder : NSObject

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

- (instancetype)initWithInput:(NSURL*) input output:(NSURL*) output;
+ (instancetype)transcoderWithInput:(NSURL*) input output:(NSURL*) output;

/* =================================================================================== */
// MARK: - public properties
/* =================================================================================== */

@property (strong, readonly) NSURL* inputURL;
@property (strong, readonly) NSURL* outputURL;
@property (strong, nonatomic, nullable) AVMutableMovie* inMovie;
@property (strong, nonatomic, nullable) AVMutableMovie* outMovie; // unused

@property (strong, nonatomic) NSMutableDictionary* param;
@property (assign, nonatomic) CMTime startTime;
@property (assign, nonatomic) CMTime endTime;

@property (nonatomic) BOOL verbose;
@property (nonatomic) int lastProgress; // for progressCallback support

// custom callback support
@property (strong, nonatomic, nullable) dispatch_queue_t callbackQueue;
@property (strong, nonatomic, nullable) dispatch_block_t startCallback;
@property (strong, nonatomic, nullable) progress_block_t progressCallback;
@property (strong, nonatomic, nullable) dispatch_block_t completionCallback;

// status as atomic readonly
@property (assign, readonly) BOOL writerIsBusy; // atomic
@property (assign, readonly) BOOL finalSuccess; // atomic
@property (strong, readonly, nullable) NSError* finalError; // atomic
@property (assign, readonly) BOOL cancelled;    // atomic

/* =================================================================================== */
// MARK: - public methods
/* =================================================================================== */

/**
 Return tracks from the input movie matching the requested media type.

 The returned tracks preserve the order from `inMovie.tracks`. An empty array
 is returned when the input movie is unavailable or has no matching tracks.

 @param mediaType Requested media type
 @return Matching input movie tracks
 */
- (NSArray<AVMovieTrack*>*) tracksForMediaType:(AVMediaType)mediaType;

/**
 Register MEManager for specified trackID

 @param meManager MEManager
 @param trackID trackID
 */
- (void) registerMEManager:(MEManager*)meManager forTrackID:(CMPersistentTrackID)trackID;

/**
 Register MEAudioConverter for specified trackID

 @param meAudioConverter MEAudioConverter
 @param trackID trackID
 */
- (void) registerMEAudioConverter:(MEAudioConverter*)meAudioConverter forTrackID:(CMPersistentTrackID)trackID;

/**
 Start export asynchronously
 */
- (void) startAsync;

/**
 Cancel export session
 */
- (void) cancelAsync;

@end

NS_ASSUME_NONNULL_END

#endif /* METranscoder_h */
