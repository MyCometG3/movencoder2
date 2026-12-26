//
//  MEAudioConverter+Internal.h
//  movencoder2
//
//  Created by Takashi Mochizuki on 2018/11/03.
//
//  Copyright (C) 2018-2026 MyCometG3
//  SPDX-License-Identifier: GPL-2.0-or-later
//

/**
 * @header MEAudioConverter+Internal.h
 * @abstract Internal interfaces for MEAudioConverter
 * @discussion This header is not intended for external use.
 * @internal
 */

#ifndef MEAudioConverter_Internal_h
#define MEAudioConverter_Internal_h

#import "MEAudioConverter.h"

/* =================================================================================== */
// MARK: -
/* =================================================================================== */

NS_ASSUME_NONNULL_BEGIN

@interface MEAudioConverter ()
{
    dispatch_queue_t _inputQueue;
    dispatch_queue_t _outputQueue;

    // Input side
    NSMutableArray* _inputBufferQueue;
    BOOL _inputFinished;
    RequestHandler _inputRequestHandler;
    dispatch_queue_t _inputRequestQueue;

    // Output side
    NSMutableArray* _outputBufferQueue;
    BOOL _outputFinished;
    dispatch_semaphore_t _outputDataSemaphore;

    // Converter
    AVAudioConverter* _audioConverter;
}

@property (assign) BOOL failed;                       // atomic override
@property (assign) AVAssetWriterStatus writerStatus;  // atomic override
@property (assign) AVAssetReaderStatus readerStatus;  // atomic override
@property (strong, nonatomic) NSMutableData *audioBufferListPool;

@end

NS_ASSUME_NONNULL_END

#endif /* MEAudioConverter_Internal_h */
