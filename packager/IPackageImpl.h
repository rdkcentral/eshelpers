/*
 * If not stated otherwise in this file or this component's LICENSE file the
 * following copyright and licenses apply:
 *
 * Copyright 2025 RDK Management
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 *
 */
#pragma once

// @stubgen:skip

#include <string>
#include <memory>
#include <map>
#include <vector>
#include <set>

namespace packagemanager
{
    enum Result : uint8_t
    {
        SUCCESS,
        FAILED,
        VERIFICATION_FAILURE,
        VERSION_MISMATCH,
        PERSISTENCE_FAILURE
    };

    typedef enum : uint8_t
    {
        UNKNOWN = 0,
        INTERACTIVE,
        SYSTEM
    } ApplicationType;

    struct ConfigMetaData
    {
        bool dial = false;
        bool wanLanAccess = false;
        bool thunder = false;
        int32_t systemMemoryLimit = 0;
        int32_t gpuMemoryLimit = 0;
        std::vector<std::string> envVars;
        uint32_t userId = 0;
        uint32_t groupId = 0;
        uint32_t dataImageSize = 0;

        bool resourceManagerClientEnabled = false;
        std::string dialId;
        std::string command;
        ApplicationType appType = UNKNOWN;
        std::string appPath;
        std::string runtimePath;

        std::string logFilePath;
        uint32_t logFileMaxSize = 0;
        std::string logLevels; // json array of strings
        bool mapi = false;
        std::set<std::string> fkpsFiles;
        std::string ralfPkgPath; // json string containing ralf dependency details

        std::string fireboltVersion;
        bool enableDebugger = false;

        std::string packageFormat;
        std::string mimeType;
        std::string runtimeType;
        std::string capabilities;
        std::string md5Hash;
    };

    typedef std::map<std::string, std::string> PackageSpecifierRuntimeMap;

    typedef std::pair<std::string, std::string> ConfigMetadataKey;
    typedef std::map<ConfigMetadataKey, ConfigMetaData> ConfigMetadataArray;

    typedef std::pair<std::string, std::string> NameValue;
    typedef std::vector<NameValue> NameValues;
    class IPackageImpl
    {
    public:
        virtual ~IPackageImpl() = default;

        virtual Result Initialize(const std::string &configStr, ConfigMetadataArray &aConfigMetadata) = 0;

        virtual Result Install(const std::string &packageId, const std::string &version, const NameValues &additionalMetadata, const std::string &fileLocator, ConfigMetaData &configMetadata) = 0;
        virtual Result Uninstall(const std::string &packageId) = 0;

        virtual Result Lock(const std::string &packageId, const std::string &version, std::string &unpackedPath, ConfigMetaData &configMetadata, NameValues &additionalLocks) = 0;
        virtual Result Unlock(const std::string &packageId, const std::string &version) { return SUCCESS; }
        // Return resolved dependency ID/version pairs without locking packages.
        // SUCCESS with an empty list means no package dependencies; failures clear the output.
        virtual Result GetPackagesRequired(const std::string &packageId, const std::string &version, NameValues &packages) { return SUCCESS; }
        virtual Result GetFileMetadata(const std::string &fileLocator, std::string &packageId, std::string &version, ConfigMetaData &configMetadata) { return SUCCESS; }

        virtual Result GetInstalledPackageMetadata(const std::string &packageId, const std::string &version, std::string &config) { return SUCCESS; }
        virtual Result GetConfigListForInstalledPackages(const std::string &filter, std::string &config) { return SUCCESS; }

        // Returns the ids of the currently running (locked) applications that use the
        // given package - they are the package or depend on it, directly or transitively.
        // Only top-level applications are reported; restarting one refreshes its whole
        // dependency chain, so intermediate libraries are not listed.
        //
        // The package is matched by id only, deliberately without a version: running
        // instances are locked on the version that was installed at Lock time, which may
        // be older than the version just installed.
        //
        // applicationIds: the ids serialized as a compact JSON array of strings -
        // "[]" when no running application uses the package.
        //
        // Returns: SUCCESS - applicationIds holds the JSON array. Backends with their
        // own initialization state (e.g. a mount-tracking backend) may return FAILED
        // when called before their Initialize(); the default implementation has no
        // state and always succeeds with an empty array.
        //
        // The default implementation reports an empty array: backends without
        // mount/lock tracking have no running applications to report.
        virtual Result GetRunningApplicationsUsingPackage(const std::string &packageId, std::string &applicationIds)
        {
            applicationIds = "[]";
            return SUCCESS;
        }

        // Associate the runtime with a particular packagespecifier.
        // packageSpecifier: the identifier of the runtime environment.
        // packageId: the identifier of the package to associate with the runtime.
        virtual Result SetPackageSpecifierRuntime(const std::string &packageSpecifier, const std::string &packageId) { return SUCCESS; }

        // Get the list of runtimes associated with package specifiers.
        // runtimes: the list of package specifier-runtime pairs.
        virtual Result GetPackageSpecifierRuntimes(PackageSpecifierRuntimeMap &rtPkgSpecifierList)
        {
            rtPkgSpecifierList.clear();
            return SUCCESS;
        }

        static std::shared_ptr<packagemanager::IPackageImpl> instance();
    };

}
