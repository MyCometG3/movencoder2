//
//  METranscoder+Registration.h
//  movencoder2
//
//  Internal registration hooks used by the command-line composition layer.
//
//  Copyright (C) 2018-2026 MyCometG3
//  SPDX-License-Identifier: GPL-2.0-or-later
//

#ifndef METranscoder_Registration_h
#define METranscoder_Registration_h

#import "METranscoder.h"

@class MEManager;
@class MEAudioConverter;

NS_ASSUME_NONNULL_BEGIN

@interface METranscoder (Registration)

- (void)registerMEManager:(MEManager *)manager
               forTrackID:(CMPersistentTrackID)trackID;

- (void)registerMEAudioConverter:(MEAudioConverter *)converter
                       forTrackID:(CMPersistentTrackID)trackID;

@end

NS_ASSUME_NONNULL_END

#endif /* METranscoder_Registration_h */
