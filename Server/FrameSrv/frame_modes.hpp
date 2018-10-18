#pragma once

struct FrameMode
{
	const QString cyr_name;
	const QString name;
	const int string_count, col_count;
	const int n_subframes;
	const int n_pix;
};

static const FrameMode& GetFrameModeParams(const QString& name)
{
	static const FrameMode 
		upk{ "УПК", "UPK", 1528, 4608, 1, 1528 * 4608 },
		spk{ "ШПК", "SPK", 2038, 4608, 1, 2038 * 4608 },
		fkpch{ "ФКПЧ", "FKPCH", 489, 1328, 8, 489 * 1328 };

	static const QMap<QString, const FrameMode*> name2mode({
		{ "УПК", &upk },
		{ "ШПК", &spk },
		{ "ФКПЧ", &fkpch },
	});

	static const QMap<QString, const FrameMode*> latname2mode({
		{ "UPK", &upk },
		{ "SPK", &spk },
		{ "ФКПЧ", &fkpch },
	});

	if (name2mode.constFind(name) != name2mode.cend())
		return *name2mode[name];

	if (latname2mode.constFind(name) != latname2mode.cend())
		return *latname2mode[name];

	throw std::invalid_argument("Неверное название режима!");
}

static bool GetFrameModeParams(const QString& name, FrameMode const** dest)
{
	try
	{
		const FrameMode& mode = GetFrameModeParams(name);
		*dest = &mode;
		return true;
	}
	catch (const std::exception&)
	{
		*dest = nullptr;
		return false;
	}
}
