///                                                                           
/// Langulus::Module::FileSystem                                              
/// Copyright (c) 2016 Dimo Markov <team@langulus.com>                        
/// Part of the Langulus framework, see https://langulus.com                  
///                                                                           
/// SPDX-License-Identifier: GPL-3.0-or-later                                 
///                                                                           
#include "Folder.hpp"
#include "FileSystem.hpp"


/// Folder constructor                                                        
///   @param producer the folder producer                                     
///   @param descriptor instructions for configuring the folder               
Folder::Folder(FileSystem const* producer, Neat const& descriptor)
   : Downcastable {this}
   , ProducedFrom {producer, descriptor} {
   VERBOSE_VFS("Initializing...");

   // Get a path from the descriptor                                    
   if (not descriptor.ExtractTag<Tags::Name, Tags::Path>(mFolderPath))
      descriptor.ExtractDataAs(mFolderPath);
   if (not mFolderPath) {
      // LOCAL (not upstream): the tag/data extraction finds nothing on   
      // wip although the path is in the descriptor - scan the buckets    
      auto scan = [&](Many const& block) {
         if (mFolderPath or not block.GetCount())
            return;
         if (block.template IsExact<Path>())
            mFolderPath = block.template As<Path>();
         else if (block.template IsExact<Text>())
            mFolderPath = block.template As<Text>();
      };
      descriptor.ForEachData([&](Many const& bucket) {
         if (bucket.IsDeep())
            bucket.ForEach([&](Many const& inner) { scan(inner); });
         else
            scan(bucket);
         return mFolderPath ? Loop::Break : Loop::Continue;
      });
   }
   LglsAssert(mFolderPath, "Can't interface empty directory path");

   // Check if folder exists, and retrieve its info                     
   if (0 != PHYSFS_stat(mFolderPath.GetRaw(), &mFolderInfo)) {
      LglsAssert(
         mFolderInfo.filetype == PHYSFS_FILETYPE_DIRECTORY,
         "Path `", mFolderPath, "` doesn't point to a regular directory"
      );

      mExists = true;
      mIsReadOnly = mFolderInfo.readonly;
      VERBOSE_VFS("Interfaces existing directory: ", mFolderPath);
   }
   else {
      VERBOSE_VFS("Interfaces non-existing directory: ", mFolderPath);
   }

   Couple(descriptor);
   VERBOSE_VFS("Initialized");
}

/// React on environmental change                                             
void Folder::Refresh() {}

/// First stage destruction
void Folder::Teardown() {
   ProducedFrom<FileSystem>::Teardown();
   Things::Folder::Teardown();
}

/// Create or delete files and subfolders under this folder                   
void Folder::Create(Verb&) {
   TODO();
}

/// Select files and subfolders under this folder                             
void Folder::Select(Verb&) {
   TODO();
}

/// Get a file interface, from a path that resides in this folder             
///   @param filename path relative to this folder                            
///   @return the file interface                                              
auto Folder::RelativeFile(Path const& filename) const -> Ref<Things::File> {
   return GetProducer()->GetFile(mFolderPath / filename);
}

/// Get a subfolder interface, from a path that resides in this folder        
///   @param dirname path relative to this folder                             
///   @return the folder interface                                            
auto Folder::RelativeFolder(Path const& dirname) const -> Ref<Things::Folder> {
   return GetProducer()->GetFolder(mFolderPath / dirname);
}