#define VERSION "[0.0.8]"
//	VERSION 0.0.2 NOTES:
//		-Optimizations
//		-Steps towards cross-platform compatibility
//		-Language localization
//		-Fixed UI position in window offset
//
//
//	VERSION 0.0.3 NOTES:
//		-UI getting closer to the final product
//		-Added Texture rendering functionality to render corresponding to icons to buttons 
//		or to different elements
//		-Added new Ui_Element primitives - Icon, Toggle and Containers
//		-Recording delta time and fps data so that ui and water movement is framerate independent based on delta time scaling
//		-Added win32 platform specific code for getting time, so right now the code is not compaitble at its current state with web
//		Current Identified Bugs:
//			-Interacting the slider with the mouse while also using the play/control buttons causes unintended behavior
//
//	VERSION 0.0.31 NOTES:
//		-Fixed bug with slider time travel interaction
//
//	VERSION 0.0.32 NOTES:
//		-New models
//		-Fixed bugs
//		
//
//	VERSION 0.0.4 NOTES:
//		-Able to switch between different stations and show it on each view
//		-Fixed bugs
//		-More stable screen system
//		-Added new ui element primitive
//		
//	VERSION 0.0.41 NOTES:
//		-Models for turkey point, using default models for other places i havent implemented yet
//		-Ui rendering icons in the individual screens to let the user know what screen is what
//		
//	VERSION 0.0.42 NOTES:
//		-Better timestamp and clock string representation
//		-Bug fixes
//
//	VERSION 0.0.43 NOTES:
//		-Differentiate between bold and non bolded fonts for better text visibility
//		-Added quirks to the models such as a turkey and the statue of liberty, each model that i make should have a quirk
//		related to the place the model represents
//		-Bug fixes
//		
//	VERSION 0.0.44 NOTES:
//		-Fixed projection matrix not matching when window changes
//		-Speed toggle
//		-Bug fixes 
//	VERSION 0.0.5 NOTES:
//		-Added offline tidal predictions for non-live areas 
//		-Restructured how stations are initialized
//		-Keeping track of the status of a request beyond the bounds of the api
//		-More ui elements being used in a view panels 
//		-Adjusted the way we are handling timestamps when views arent sync or have the same amount
//		-Fixed bugs regarding flickering with the slider button
//		-more Bug fixes 
//
//	VERSION 0.0.51 NOTES:
//		-Added labeled ui button for selecting area
//		-Bug fixes
//	VERSION 0.0.8 NOTES:
//		-Bug fixes:
//			-Fixed popui element scroll wheel from going from one position to another
//		-Fixed text translations
//		-Added 2d view texture for select locations while also adding default textures for others that havent been fully implemented
//		-Changed view panels border color corresponging to its view position color
//		-New models
//
//









#define DEBUG_BUILD 0
#define RELEASE_BUILD 1
#ifdef DEBUG
#define BUILD DEBUG_BUILD
#elif RELEASE
#define BUILD RELEASE_BUILD
#endif

