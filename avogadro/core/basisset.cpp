/******************************************************************************
  This source file is part of the Avogadro project.
  This source code is released under the 3-Clause BSD License, (see "LICENSE").
******************************************************************************/

#include "basisset.h"

namespace Avogadro::Core {

unsigned int BasisSet::homo(ElectronType type = Paired) const
{
  const unsigned int l = lumo(type);
  return l > 0 ? l - 1 : 0;
}

unsigned int BasisSet::lumo(ElectronType type) const
{
  // Orbitals are numbered from one: the LUMO is the first orbital after the
  // last occupied one, so with n occupied orbitals it is number n + 1.
  const int spin = (type == Beta) ? 1 : 0;

  // check if we have occupancy data - more accurate
  const std::vector<unsigned char>& occupancy = m_moOccupancy[spin];
  for (unsigned int i = 0; i < occupancy.size(); ++i) {
    if (occupancy[i] == 0)
      return i + 1;
  }

  // fall back to electron count
  if (type == Paired && m_electrons[1] > 0) {
    // Separate alpha and beta counts were set (open shell, or closed shell
    // given as alpha = beta = N/2). m_electrons[0] is then the alpha count,
    // not the total, and the highest occupied orbital of either spin is the
    // alpha HOMO.
    return m_electrons[0] + 1;
  }
  if (type == Paired) {
    // closed shell (supports odd number of electrons)
    return m_electrons[0] / 2 + (m_electrons[0] % 2) + 1;
  }
  // open shell: separate alpha and beta counts, one electron per orbital
  return m_electrons[spin] + 1;
}

void BasisSet::setElectronCount(unsigned int n, ElectronType type)
{
  switch (type) {
    case Paired:
      m_electrons[0] = n;
      m_electrons[1] = 0;
      break;
    case Alpha:
      m_electrons[0] = n;
      break;
    case Beta:
      m_electrons[1] = n;
      break;
    default:
      // Shouldn't hit this condition.
      ;
  }
}

unsigned int BasisSet::electronCount(ElectronType type) const
{
  switch (type) {
    case Paired:
    case Alpha:
      return m_electrons[0];
    case Beta:
      return m_electrons[1];
    default:
      // Shouldn't hit this condition.
      return 0;
  }
}

void BasisSet::setSymmetryLabels(const std::vector<std::string>& labels,
                                 ElectronType type)
{
  if (type == Paired || type == Alpha)
    m_symmetryLabels[0] = labels;
  else
    m_symmetryLabels[1] = labels;
}

void BasisSet::setMolecularOrbitalEnergy(const std::vector<double>& energies,
                                         ElectronType type)
{
  if (type == Beta)
    m_moEnergy[1] = energies;
  else
    m_moEnergy[0] = energies;
}

void BasisSet::setMolecularOrbitalOccupancy(
  const std::vector<unsigned char>& occ, ElectronType type)
{
  if (type == Beta)
    m_moOccupancy[1] = occ;
  else
    m_moOccupancy[0] = occ;
}

} // namespace Avogadro::Core
