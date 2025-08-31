//
//  ESGLView.h
//  RCDRKXMovie
//
//  Created by Kolyvan on 22.10.12.
//  Copyright (c) 2012 Konstantin Boukreev . All rights reserved.
//
//  https://github.com/kolyvan/RCDRKXMovie
//  this file is part of RCDRKXMovie
//  RCDRKXMovie is licenced under the LGPL v3, see lgpl-3.0.txt

#import <UIKit/UIKit.h>

@class RCDRKXVideoFrame;
@class RCDRKXMovieDecoder;

@interface RCDRKXMovieGLView : UIView

- (id) initWithFrame:(CGRect)frame;
- (void) render: (RCDRKXVideoFrame *) frame;
- (void) flush;

- (UIImage *)curImage;

@end

