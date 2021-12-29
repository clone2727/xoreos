/* xoreos - A reimplementation of BioWare's Aurora engine
 *
 * xoreos is the legal property of its developers, whose names
 * can be found in the AUTHORS file distributed with this source
 * distribution.
 *
 * xoreos is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 *
 * xoreos is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with xoreos. If not, see <http://www.gnu.org/licenses/>.
 */

// Inspired by ScummVM's config file and manager code

/** @file
 *  The global config manager.
 */

#ifndef COMMON_CONFIGMAN_H
#define COMMON_CONFIGMAN_H

#include <memory>
#include <string>

#include "src/common/types.h"
#include "src/common/error.h"
#include "src/common/singleton.h"

namespace Common {

class ConfigFile;
class ConfigDomain;

class SeekableReadStream;
class WriteStream;

/** Special config realms. */
enum ConfigRealm {
	kConfigRealmDefault , ///< Application or game defaults.
	kConfigRealmGameTemp  ///< Temporary game settings/properties.
};

/** The global config manager, storing all config keys. */
class ConfigManager : public Singleton<ConfigManager> {
public:
	ConfigManager();
	~ConfigManager();

	/** Return the config file that's currently in use. */
	std::string getConfigFile() const;

	/** Set the config file to use. */
	void setConfigFile(const std::string &file = "");

	/** Clear everything except the command line options. */
	void clear();
	/** Clear the command line options. */
	void clearCommandline();

	/** Does the config file exist? */
	bool fileExists() const;

	/** Was at least on setting changed? */
	bool changed() const;

	/** Load from the default config file. */
	bool load();
	/** Load from a generic read stream. */
	void load(SeekableReadStream &stream);

	/** Save to the default config file. */
	bool save();
	/** Save to a generic write stream. */
	void save(WriteStream &stream, bool clearChanged = false);

	/** Create a new, empty config. */
	void create();

	/** Find the game domain using this path. */
	std::string findGame(const std::string &path);
	/** Create the game domain with this path and target. */
	std::string createGame(const std::string &path, std::string target = "");

	/** Does the specified game domain exist? */
	bool hasGame(const std::string &gameID);

	/** Set the game domain to gameID. */
	bool setGame(const std::string &gameID = "");

	/** Are we currently in a game? */
	bool isInGame() const;

	bool hasKey(const std::string &key) const;
	bool getKey(const std::string &key, std::string &value) const;

	// Specialized getters
	std::string getString(const std::string &key) const;
	bool        getBool  (const std::string &key) const;
	int         getInt   (const std::string &key) const;
	double      getDouble(const std::string &key) const;

	std::string getString(const std::string &key, const std::string &def) const;
	bool        getBool  (const std::string &key,       bool         def) const;
	int         getInt   (const std::string &key,       int          def) const;
	double      getDouble(const std::string &key,       double       def) const;

	void setKey(const std::string &key, const std::string &value, bool update = false);

	// Specialized setters
	void setString(const std::string &key, const std::string &value, bool update = false);
	void setBool  (const std::string &key,       bool         value, bool update = false);
	void setInt   (const std::string &key,       int          value, bool update = false);
	void setDouble(const std::string &key,       double       value, bool update = false);

	/** Set a config value in a specific realm. */
	void setKey(ConfigRealm realm, const std::string &key, const std::string &value);

	// Specialized realm setters
	void setString(ConfigRealm realm, const std::string &key, const std::string &value);
	void setBool  (ConfigRealm realm, const std::string &key,       bool         value);
	void setInt   (ConfigRealm realm, const std::string &key,       int          value);
	void setDouble(ConfigRealm realm, const std::string &key,       double       value);

	/** Overwrite the current config with the defaults. */
	void setDefaults();

	bool hasDefaultKey(const std::string &key) const;
	std::string getDefaultKey(const std::string &key) const;

	// Specialized defaults getters
	std::string getDefaultString(const std::string &key) const;
	bool        getDefaultBool  (const std::string &key) const;
	int         getDefaultInt   (const std::string &key) const;
	double      getDefaultDouble(const std::string &key) const;

	/** Set a config value that came from the command line. */
	void setCommandlineKey(const std::string &key, const std::string &value);

private:
	static const char *kDomainApp; ///< The name of the application domain.

	std::string _configFile; ///< The config file to use.

	bool _changed;

	std::unique_ptr<ConfigFile> _config; ///< The actual config.

	std::unique_ptr<ConfigDomain> _domainDefaultApp;  ///< Application defaults domain.
	std::unique_ptr<ConfigDomain> _domainDefaultGame; ///< Game defaults domain.
	std::unique_ptr<ConfigDomain> _domainCommandline; ///< Command line domain.
	std::unique_ptr<ConfigDomain> _domainGameTemp;    ///< Temporary game settings domain.

	ConfigDomain *_domainApp;  ///< Application domain, pointer into the config file.
	ConfigDomain *_domainGame; ///< Game domain, pointer into the config file.

	static std::string getDefaultConfigFile();

	std::string createGameID(const std::string &path);

	// Helpers
	bool hasKey(const ConfigDomain *domain, const std::string &key) const;
	bool getKey(const ConfigDomain *domain, const std::string &key, std::string &value) const;
	bool setKey(ConfigDomain *domain, const std::string &key, const std::string &value);
};

} // End of namespace Common

/** Shortcut for accessing the config manager. */
#define ConfigMan Common::ConfigManager::instance()

#endif // COMMON_CONFIGMAN_H
