//
//  MEManager+Internal.h
//  movencoder2
//
//  Created by Takashi Mochizuki on 2018/12/02.
//
//  Copyright (C) 2018-2026 MyCometG3
//  SPDX-License-Identifier: GPL-2.0-or-later
//

/**
 * @header MEManager+Internal.h
 * @abstract Internal interfaces for MEManager categories
 * @discussion
 * This header exposes internal properties and methods needed by category
 * implementations. Not for external use.
 * @internal
 */

#ifndef MEManager_Internal_h
#define MEManager_Internal_h

#import "MEManager.h"
#import "MECommon.h"
#import "MEUtils.h"

@class MEFilterPipeline;
@class MEEncoderPipeline;
@class MESampleBufferFactory;
@class MEVideoEncoderConfig;

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

@interface MEManager ()
{
    AVFrame* input;

    struct AVFPixelFormatSpec pxl_fmt_filter;  // Pixel format spec for filter

    struct AVFrameColorMetadata cachedColorMetadata;  // Cache for input color metadata

    void* inputQueueKey;
    void* outputQueueKey;

    dispatch_queue_t _inputQueue;
    dispatch_queue_t _outputQueue;
}

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

// Pipeline components
@property (nonatomic, strong, readwrite) MEFilterPipeline *filterPipeline;
@property (nonatomic, strong, readwrite) MEEncoderPipeline *encoderPipeline;
@property (nonatomic, strong, readwrite) MESampleBufferFactory *sampleBufferFactory;

// Synchronization semaphores as private properties (delegated to pipeline components)
@property (readonly, nonatomic, strong) dispatch_semaphore_t timestampGapSemaphore;
@property (readonly, nonatomic, strong) dispatch_semaphore_t filterReadySemaphore;
@property (readonly, nonatomic, strong) dispatch_semaphore_t encoderReadySemaphore;
@property (readonly, nonatomic, strong) dispatch_semaphore_t eagainDelaySemaphore;

// Queue management
@property (nonatomic, strong) dispatch_queue_t inputQueue;
@property (nonatomic, strong) dispatch_block_t inputBlock;
@property (nonatomic, strong) dispatch_queue_t outputQueue;
@property (atomic) BOOL queueing;  // Made atomic - accessed across input/output queues
@property (atomic) CMTimeScale time_base;  // Made atomic - accessed across input/output queues
@property (nonatomic) CMTimeScale timeBase;
@property (atomic, strong, nullable) __attribute__((NSObject)) CMFormatDescriptionRef desc;  // Made atomic - for output CMSampleBufferRef
@property (atomic, strong, nullable) __attribute__((NSObject)) CFDictionaryRef pbAttachments; // Made atomic - for CVImageBufferRef

// Cross-queue state
@property (atomic, readwrite) int64_t lastEnqueuedPTS; // Made atomic - for Filter, accessed across queues
@property (atomic, readwrite) int64_t lastDequeuedPTS; // Made atomic - for Filter, accessed across queues
@property (atomic, assign) BOOL colorMetadataCached;

// Public status redeclarations
@property (readwrite) BOOL failed; // public atomic redefined
@property (readwrite) AVAssetWriterStatus writerStatus; // MEInput
@property (readwrite) AVAssetReaderStatus readerStatus; // MEOutput

// Configuration management
@property (atomic, strong, readwrite, nullable) MEVideoEncoderConfig *videoEncoderConfig; // lazy from videoEncoderSetting
@property (atomic, assign) BOOL configIssuesLogged;

// Computed properties
@property (readonly) BOOL videoFilterIsReady;
@property (readonly) BOOL videoFilterEOF;
@property (readonly) BOOL filteredValid;
@property (readonly) BOOL videoEncoderIsReady;
@property (readonly) BOOL videoEncoderEOF;
@property (readonly) BOOL videoFilterFlushed;
@property (readonly) BOOL videoEncoderFlushed;

// Internal frame and queue-key access
- (void *)input; // AVFrame*
- (void)setInput:(void *)frame; // AVFrame*
- (struct AVFrameColorMetadata *)cachedColorMetadata;
- (struct AVFPixelFormatSpec *)pxl_fmt_filter;
- (void *)inputQueueKeyPtr;
- (void *)outputQueueKeyPtr;

@end

NS_ASSUME_NONNULL_END

#endif /* MEManager_Internal_h */
