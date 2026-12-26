# Universe checklist

`[x]` done, `[~]` partial or simplified, `[ ]` not done. Judged from code and headless tests.

## A. What you asked for in chat

- [x] One C file, built with emcc
- [x] One universe from a single point, one rule set
- [x] Parcel count conserved
- [~] Far more, much smaller matter
- [~] Gradual clumping, heating, then fusion
- [~] Visible supernova, matter leaving in all directions
- [~] Black holes form, stay small, swallow gradually
- [~] Black hole light bending (screen-space approximation)
- [~] Lighting: starlight lights nearby gas
- [~] Black hole, white hole, wormhole objects
- [~] Higher speeds (limited by step time)
- [ ] Spacetime warp from real relativity, not a lens effect
- [ ] Stars look like stars and pass through every life stage
- [ ] White dwarfs, neutron stars, red giants
- [ ] Galaxies with spiral arms and central black holes
- [ ] Accretion disks made of particles
- [ ] Planets and moons, each different
- [ ] Solid collisions, tearing, disintegration; nothing passes through
- [ ] Tidal disruption streams
- [ ] Realistic light and shadow on planets
- [ ] Telescope-like appearance
- [ ] Zoom reveals more detail
- [ ] True relative scales
- [ ] Semi-3D / 3D
- [ ] Better mobile interface
- [ ] Antimatter, radiation, magnetism, quantum effects
- [ ] Microwave background and real cosmic history
- [ ] Life and civilizations
- [ ] Save, load, inspect, overlays, follow
- [ ] No lag

## A2. Latest requests (to-do)

- [~] Stars born from gas, with phases: protostar, main sequence, giant, remnant
- [~] White dwarfs, neutron stars, pulsars, supernovae, planetary nebulae
- [~] Planets formed with stars (their masses are far too large)
- [~] Collisions: merge or shatter; black holes merge and tear stars apart (not seen on screen yet)
- [~] Nebulae and ionised gas colours
- [~] Particle ejector (not tried by hand)
- [~] Wormhole mouths show the other side (not checked)
- [~] Swirling, cooling opening
- [~] Show it visually, not as text
- [ ] All galaxy types, including spirals
- [ ] Pillars of Creation and similar structures
- [ ] True scales of size, distance and mass
- [ ] Relativity beyond the lensing effect; full physics
- [ ] Better universe boundary (the view now wraps when panned; not checked)
- [ ] Faster steps

## B. Every bullet in your requirements file

Not individually assessed yet, so all are left unchecked.


### GRAVITY UNIVERSE — EXTREME COMPLETE REALITY SIMULATOR REQUIREMENTS

### Maximum scope, maximum fidelity, maximum complexity, maximum performance

### Existing Emscripten project — preserve the current engine and renderer

### 1. Total simulation scope
- [ ] 1. Simulate a dynamic universe containing matter, antimatter, particles, fields, radiation, spacetime, energy, celestial bodies, environments, chemistry, life, cognition, societies, and technology.
- [ ] 2. Support the largest practical range of scales, from subatomic and quantum-inspired processes to planets, stars, galaxies, clusters, and cosmological structure.
- [ ] 3. Support the widest practical range of timescales, from extremely short particle interactions and collisions to stellar lifetimes, planetary evolution, galactic evolution, biological evolution, and cosmic expansion.
- [ ] 4. Support both naturally emergent systems and explicit user-created sandbox interventions.
- [ ] 5. Allow systems to form, evolve, interact, transform, collapse, disperse, merge, fragment, die, and produce new systems.
- [ ] 6. Ensure simulation systems are coupled: one subsystem's state and events must influence other relevant subsystems.
- [ ] 7. Include all major known physical phenomena that can be represented at an appropriate fidelity, plus explicitly identified theoretical, speculative, or phenomenological models.
- [ ] 8. Avoid artificial limitations in the number of object types, material types, interaction types, simulation scenarios, and possible evolutionary outcomes except where required by actual hardware or model limits.
- [ ] 9. Support configurable levels of physical detail while preserving coherent behavior between levels.
- [ ] 10. Make the universe capable of producing unexpected but physically consistent structures and histories instead of following a fixed scripted sequence.
- [ ] 11. Allow empty, sparse, dense, chaotic, stable, hostile, extreme, unusual, and highly complex universes.
- [ ] 12. Allow multiple universes or separate simulation instances if the system's resource budget supports them.
- [ ] 13. Provide a comprehensive model of state, causality, interactions, history, and observable outcomes.
- [ ] 14. Make all modeled systems inspectable, measurable, reproducible, and controllable.

### 2. Absolute performance and no-lag experience
- [ ] 15. The application must feel continuously responsive during every supported simulation and rendering workload.
- [ ] 16. No noticeable input delay, camera lag, UI lag, stutter, hitching, frame freezing, long pauses, or uncontrolled slowdown.
- [ ] 17. No avoidable frame drops during ordinary navigation, zooming, selection, object creation, simulation speed changes, or inspection.
- [ ] 18. No avoidable pauses during large scenario initialization, particle creation, object loading, simulation reset, or state changes.
- [ ] 19. No unbounded performance degradation as objects form, collide, fragment, evolve, or accumulate.
- [ ] 20. No unnecessary work on objects or regions that cannot affect the current simulation or view at the required fidelity.
- [ ] 21. No avoidable repeated calculations, redundant state updates, needless allocations, excessive copying, wasteful memory access, or inefficient data representation.
- [ ] 22. No excessive CPU, GPU, WASM, memory, bandwidth, or rendering workload for a given level of visual and physical detail.
- [ ] 23. Maximum practical frame rate, simulation throughput, stability, responsiveness, and visual quality on the user's available hardware.
- [ ] 24. High frame-rate rendering must remain smooth while the simulation is running at normal speed, accelerated time, or reduced fidelity.
- [ ] 25. The simulation must remain responsive when the user interacts with massive particle populations, dense star systems, complex fields, large structures, or numerous objects.
- [ ] 26. The simulation must remain responsive while objects are selected, inspected, tracked, followed, edited, or viewed through overlays.
- [ ] 27. No single expensive feature should cause the entire application to freeze.
- [ ] 28. No memory leaks, runaway allocations, unbounded queues, uncontrolled object growth, or progressive loss of responsiveness.
- [ ] 29. No avoidable garbage-collection stalls or allocation-related hitches in browser-side components.
- [ ] 30. No unnecessary synchronization stalls between simulation, rendering, UI, and asset work.
- [ ] 31. No avoidable shader compilation stalls or first-use rendering hitches.
- [ ] 32. No uncontrolled memory fragmentation or frequent large memory reallocations.
- [ ] 33. No uncontrolled performance collapse when zooming from cosmological scales to planetary or microscopic scales.
- [ ] 34. No uncontrolled slowdown when switching visual layers, simulation modes, object types, or physical fidelity settings.
- [ ] 35. Stable performance under long-running simulation, including hours or days of simulated evolution.
- [ ] 36. Graceful handling of hardware limits without crashes, frozen interfaces, corrupted states, or abrupt loss of the simulation.
- [ ] 37. Adaptive quality must preserve the most important physical behavior and user experience when resource pressure rises.
- [ ] 38. Performance must be measured across actual workloads, not judged only by an empty scene or a tiny particle demo.
- [ ] 39. Performance diagnostics must reveal frame time, simulation time, steps per second, memory usage, active particle/object counts, workload pressure, and quality changes.
- [ ] 40. The user's experience must prioritize responsiveness while maintaining the highest accuracy and detail the current machine can sustain.
- [ ] 41. Avoid claiming literally zero latency or unlimited computation; require no perceptible lag within supported hardware, scenarios, and configured fidelity.

### 3. Maximum optimization and efficiency
- [ ] 42. Maximum practical optimization of all simulation, rendering, memory, UI, loading, interaction, and data-transfer paths.
- [ ] 43. Maximum practical CPU utilization without starving the UI or browser.
- [ ] 44. Maximum practical graphics hardware utilization using the existing renderer and graphics API.
- [ ] 45. Maximum practical WebAssembly execution performance within the existing Emscripten configuration.
- [ ] 46. Maximum practical SIMD/vectorization and parallel execution where supported by the current environment.
- [ ] 47. Maximum practical memory locality, cache efficiency, batching, instancing, and data reuse.
- [ ] 48. Maximum practical reduction of expensive operations while retaining the required accuracy.
- [ ] 49. Maximum practical scalability from small test scenarios to the largest viable scenarios.
- [ ] 50. Maximum practical balance between physical fidelity, rendering detail, frame rate, and simulation throughput.
- [ ] 51. Maximum practical use of multi-resolution simulation, adaptive detail, temporal refinement, spatial refinement, and coarse-grained models.
- [ ] 52. Maximum practical avoidance of unnecessary computation in distant, inactive, stable, or low-impact regions.
- [ ] 53. Maximum practical efficiency for particle interactions, gravity, collision detection, fluid behavior, fields, radiation, chemistry, rendering, and object inspection.
- [ ] 54. Maximum practical efficiency of memory use for millions of data records or other large supported populations.
- [ ] 55. Maximum practical efficiency of data loading, saving, serialization, scenario creation, asset management, and state restoration.
- [ ] 56. Maximum practical efficiency of user interaction, picking, object tracking, selection, camera motion, and inspector updates.
- [ ] 57. Maximum practical reduction in redundant simulation and rendering state.
- [ ] 58. Performance improvements must not silently break conservation, causality, stability, determinism, or visual correctness.
- [ ] 59. Fidelity and optimization controls must clearly communicate what is being approximated or reduced.
- [ ] 60. No optimization may be presented as exact physics if it changes the model materially.

### 4. Universe state, simulation time, and causality
- [ ] 61. Complete and consistent universe state across all modeled scales and systems.
- [ ] 62. Simulation time, local time, proper-time approximations, cosmological time, and time-scale controls.
- [ ] 63. Deterministic seeded universes and repeatable simulation histories when configured.
- [ ] 64. Configurable simulation speed, pause, resume, single-step, rewind/history replay where supported, reset, restart, and branching from a saved state.
- [ ] 65. Multiple clocks for processes with different timescales.
- [ ] 66. Event ordering, causal relationships, interaction histories, and source-to-effect tracing.
- [ ] 67. Consistent handling of delayed effects, signal propagation, light travel time, radiation transport, and causality in relativistic models.
- [ ] 68. No unexplained instantaneous influence across distances where the selected physics model requires propagation.
- [ ] 69. Clear distinctions between physical simulation time, rendering interpolation, UI time, and accelerated time.
- [ ] 70. No hidden time jumps or unexplained state transitions.
- [ ] 71. No state corruption after changing speed, pausing, resuming, changing fidelity, saving, loading, or resetting.
- [ ] 72. Complete records of relevant transformations, births, deaths, mergers, decays, collisions, phase changes, and system formation events.
- [ ] 73. Ability to inspect object histories and major causal events.
- [ ] 74. Long-duration stability and consistent time evolution.

### 5. Units, constants, and universal physical accounting
- [ ] 75. Accurate and configurable physical constants within the selected model.
- [ ] 76. Consistent units and conversions across every subsystem.
- [ ] 77. Physically meaningful mass, energy, momentum, angular momentum, charge, temperature, density, pressure, distance, time, frequency, wavelength, and field values.
- [ ] 78. Conservation accounting for energy, mass-energy, momentum, angular momentum, charge, and relevant particle numbers.
- [ ] 79. Correct accounting for radiation, neutrino losses, fusion, annihilation, decay, accretion, ejection, gravitational binding, expansion, and other energy-transfer processes.
- [ ] 80. Clear accounting for energy and momentum entering or leaving open boundaries or modeled systems.
- [ ] 81. Correct relationships between local processes and global state.
- [ ] 82. No arbitrary energy creation, unexplained mass deletion, or untracked momentum injection.
- [ ] 83. Numerical errors, approximation errors, and conservation drift must be observable.
- [ ] 84. Stable operation across extreme values and wide dynamic ranges.
- [ ] 85. Correct dimensional relationships and physically consistent equations across all connected systems.

### 6. Particle and subatomic reality
- [ ] 86. Extensive particle species, antiparticles, internal states, masses, charges, spins, quantum numbers, lifetimes, decay modes, and interaction types.
- [ ] 87. Quarks, antiquarks, leptons, antileptons, hadrons, baryons, mesons, protons, neutrons, electrons, positrons, neutrinos, antineutrinos, photons, gluons, W/Z bosons, Higgs-related states, nuclei, isotopes, and relevant reaction products.
- [ ] 88. Model-supported particle creation, annihilation, decay, scattering, binding, excitation, ionization, and transitions.
- [ ] 89. Particle-antiparticle interactions and annihilation with physically accounted products.
- [ ] 90. Strong-interaction-inspired confinement, hadron formation, nuclear binding, and breakup.
- [ ] 91. Weak interaction-inspired decay and flavor-changing processes where modeled.
- [ ] 92. Neutrino emission, propagation, flavor oscillation abstractions, and weak interaction behavior where appropriate.
- [ ] 93. Particle energies and momenta across wide ranges.
- [ ] 94. Particle cascades, radiation showers, high-energy collisions, cosmic rays, and secondary products at a suitable fidelity.
- [ ] 95. Particle populations, distributions, thermal ensembles, density fields, and coarse-grained representations.
- [ ] 96. Particle interactions must influence fields, radiation, chemistry, heating, and large-scale matter where applicable.
- [ ] 97. Particle visualization must distinguish actual modeled entities from illustrative quantum concepts.

### 7. Quantum physics and quantum fields
- [ ] 98. Quantum state models at appropriate scales and fidelity.
- [ ] 99. Wave functions, probability amplitudes, phase, interference, superposition, tunneling, quantization, uncertainty, and state transitions.
- [ ] 100. Quantum coherence and decoherence, environment interactions, measurement models, and quantum-to-classical transitions.
- [ ] 101. Entanglement and correlated-state models where computationally meaningful.
- [ ] 102. Quantum statistics, fermionic and bosonic behavior, exclusion and occupation effects where modeled.
- [ ] 103. Quantum chemistry, atomic energy levels, molecular orbitals, transitions, emission and absorption.
- [ ] 104. Quantum tunneling in nuclear fusion, decay, and material processes.
- [ ] 105. Quantum vacuum and zero-point concepts within explicit model assumptions.
- [ ] 106. Quantum field behavior, excitations, interactions, and field fluctuations at an appropriate approximation level.
- [ ] 107. Virtual-particle depictions only as clearly identified field-theory illustrations or model quantities, never as ordinary matter appearing without accounting.
- [ ] 108. Quantum effects must be connected to the relevant physical processes and not isolated as visual gimmicks.
- [ ] 109. Quantum simulation limits and approximation quality must be inspectable.
- [ ] 110. The system must not falsely claim exact full-universe quantum-field simulation.

### 8. Fundamental forces and field interactions
- [ ] 111. Gravity, electromagnetism, strong-interaction approximations, weak-interaction approximations, and all modeled coupling relationships.
- [ ] 112. Force fields and field potentials with measurable values and visual representations.
- [ ] 113. Field propagation, sources, sinks, boundary conditions, energy, momentum, and interaction history.
- [ ] 114. Charge, current, electric potential, magnetic flux, induction, electromagnetic waves, and Lorentz force.
- [ ] 115. Field interactions with matter, particles, fluids, plasma, radiation, stars, planets, and compact objects.
- [ ] 116. Coupled field dynamics and field-matter feedback.
- [ ] 117. Multiple field strengths and scales, including weak, strong, localized, diffuse, and rapidly changing fields.
- [ ] 118. Magnetic reconnection, plasma instabilities, field topology, and energy release where modeled.
- [ ] 119. Avoidance of physically inconsistent field behavior or unaccounted energy transfer.

### 9. Gravity, orbits, and celestial mechanics
- [ ] 120. Gravity between all relevant modeled masses at the selected fidelity.
- [ ] 121. N-body systems, binaries, triples, clusters, planetary systems, star clusters, and galaxy-scale structures.
- [ ] 122. Circular, elliptical, hyperbolic, inclined, eccentric, resonant, chaotic, and precessing orbits.
- [ ] 123. Orbital energy, angular momentum, inclination, eccentricity, periapsis, apoapsis, period, escape velocity, Hill spheres, Lagrange points, Roche limits, tidal forces, and gravitational scattering.
- [ ] 124. Accretion, collapse, fragmentation, merging, tidal disruption, capture, ejection, and orbital migration.
- [ ] 125. Stable and unstable orbital configurations.
- [ ] 126. Planetary and stellar system formation from natural initial conditions.
- [ ] 127. Gravitational effects on light and radiation.
- [ ] 128. General-relativistic effects and compact-object gravity at appropriate fidelity.
- [ ] 129. Accurate gravity diagnostics, field overlays, potential maps, and trajectories.
- [ ] 130. Stable long-duration orbital evolution with measured error and drift.

### 10. Relativity, spacetime, and extreme gravity
- [ ] 131. Special relativity effects: Lorentz transformations, time dilation, length contraction, relativistic momentum and energy, Doppler shift, aberration, and light-speed constraints.
- [ ] 132. General-relativity-inspired spacetime geometry and metric effects.
- [ ] 133. Gravitational time dilation, redshift, light bending, frame dragging, geodesic approximations, and relativistic orbital dynamics.
- [ ] 134. Schwarzschild and Kerr-inspired compact-object models where supported.
- [ ] 135. Event horizons, photon spheres, ergospheres, black-hole shadows, and strong-field visual behavior.
- [ ] 136. Gravitational waves, propagation, emission, and interaction with matter or observables at an appropriate fidelity.
- [ ] 137. Curved-space light paths and lensing based on physical mass/metric state.
- [ ] 138. Consistent causal behavior and clear model boundaries.
- [ ] 139. No claim of a full numerical Einstein-field solver unless that level is actually present and validated.

### 11. Cosmology and expanding space
- [ ] 140. Big Bang hot-dense initial state and expansion of space.
- [ ] 141. Cosmological scale factor, Hubble expansion, simplified Friedmann dynamics, cosmic time, redshift, and cooling.
- [ ] 142. Early-universe matter/energy states, particle transitions, nucleosynthesis abstractions, radiation-dominated and matter-dominated epochs, and later expansion.
- [ ] 143. Density perturbations, gravitational growth, dark matter model components, baryonic matter, radiation, dark energy/cosmological constant, and large-scale structure.
- [ ] 144. Cosmic microwave background-like radiation and thermal history abstractions.
- [ ] 145. Cosmic voids, filaments, clusters, superclusters, galaxy formation, and large-scale structure.
- [ ] 146. Expansion and local gravitational binding handled consistently.
- [ ] 147. Cosmological distances, lookback time, light cones, and observable-universe limitations at a suitable fidelity.
- [ ] 148. Universe-wide density, temperature, composition, expansion rate, and structure diagnostics.
- [ ] 149. Multiple cosmological parameter configurations and reproducible initial conditions.
- [ ] 150. The Big Bang must not be represented as a conventional explosion into a pre-existing empty space.

### 12. Radiation and light
- [ ] 151. Light and radiation as physical state or transport entities at appropriate fidelity.
- [ ] 152. Photon energy, frequency, wavelength, polarization, momentum, propagation, absorption, emission, scattering, reflection, refraction, diffraction, interference, and radiation pressure.
- [ ] 153. Electromagnetic spectrum from radio to gamma rays.
- [ ] 154. Thermal radiation, blackbody spectra, synchrotron radiation, bremsstrahlung, line emission, recombination radiation, and other modeled emission mechanisms.
- [ ] 155. Doppler shift, gravitational redshift, cosmological redshift, relativistic aberration, and lensing.
- [ ] 156. Radiative transfer, opacity, optical depth, absorption spectra, emission spectra, scattering phase functions, and material response.
- [ ] 157. Heating, cooling, ionization, photoionization, photochemistry, and radiation-driven processes.
- [ ] 158. Neutrino radiation, cosmic rays, and other energy carriers at suitable levels.
- [ ] 159. Light travel time and physically appropriate propagation.
- [ ] 160. Realistic illumination, shadows, exposure, scattering, and visibility across extreme dynamic ranges.
- [ ] 161. Distinction between physical photon/radiation state and decorative glow or postprocessing.

### 13. Gas, fluid, plasma, and thermodynamics
- [ ] 162. Gas density, temperature, pressure, velocity, composition, equation of state, viscosity, sound speed, shocks, turbulence, compression, expansion, and flow.
- [ ] 163. Fluid dynamics across atmospheres, disks, nebulae, stars, oceans, accretion flows, and large-scale gas structures.
- [ ] 164. Heat transfer, thermal conduction, convection, diffusion, radiation, cooling, heating, entropy, and energy balance.
- [ ] 165. Phase transitions, melting, boiling, sublimation, condensation, freezing, ionization, dissociation, and recombination.
- [ ] 166. Plasma states, charged-particle populations, collective effects, conductivity, currents, magnetic coupling, instabilities, and radiation.
- [ ] 167. Magnetohydrodynamics and coupled gas-field behavior at appropriate fidelity.
- [ ] 168. Shock fronts, jets, winds, turbulence, magnetic reconnection, and energy dissipation.
- [ ] 169. Gas collapse, disk formation, fragmentation, accretion, star formation, and atmosphere evolution.
- [ ] 170. Stable fluid behavior and mass/energy accounting under extreme conditions.
- [ ] 171. Temperature and pressure changes must affect matter, chemistry, radiation, and material state.

### 14. Chemistry and material science
- [ ] 172. Atomic and molecular species, isotopes, composition, bonds, reactions, reaction networks, equilibrium, kinetics, catalysts, and chemical energy.
- [ ] 173. Molecular formation, dissociation, ionization, recombination, oxidation, reduction, polymerization, and photochemistry.
- [ ] 174. Chemistry dependent on temperature, pressure, radiation, fields, density, and environmental conditions.
- [ ] 175. Organic and inorganic chemistry, minerals, salts, metals, gases, liquids, solids, ices, plasmas, and complex compounds.
- [ ] 176. Chemical pathways, reaction products, energy release/absorption, and composition tracking.
- [ ] 177. Material density, elasticity, plasticity, fracture, brittleness, ductility, cohesion, friction, porosity, conductivity, heat capacity, reflectivity, emissivity, opacity, roughness, and strength.
- [ ] 178. Phase changes and material behavior under extreme pressure, heat, radiation, and gravity.
- [ ] 179. Dust and grain formation, charge, sticking, growth, fragmentation, and surface chemistry.
- [ ] 180. Chemical feedback into atmosphere, geology, life, radiation, and star/planet formation.
- [ ] 181. Physically grounded material appearance rather than arbitrary color assignment.

### 15. Stars and stellar systems
- [ ] 182. Natural star formation from gas and dust collapse, fragmentation, accretion, and ignition.
- [ ] 183. Protostars, pre-main-sequence evolution, hydrostatic balance approximations, core temperature and density, and stellar structure.
- [ ] 184. Stellar mass, composition, metallicity, luminosity, radius, temperature, spectral class, and lifetime.
- [ ] 185. Fusion pathways: proton-proton chain, CNO cycle, helium burning, advanced burning, neutron capture, and suitable nucleosynthesis processes.
- [ ] 186. Fusion energy, fuel depletion, neutrino losses, radiation pressure, convection, radiative transport, and stellar stability.
- [ ] 187. Main sequence, red giant, supergiant, white dwarf, neutron star, black hole, and other supported stellar outcomes.
- [ ] 188. Stellar winds, flares, magnetic activity, pulsation, mass loss, supernovae, novae, and remnant formation.
- [ ] 189. Binary star interactions, mass transfer, common-envelope approximations, mergers, and compact binary evolution.
- [ ] 190. Element creation and enrichment of surrounding gas/dust.
- [ ] 191. Star aging and accelerated time must reflect physical state evolution, not just age counters.
- [ ] 192. Star luminosity, color, size, and radiation must correspond to model state.

### 16. Planetary formation and planetary science
- [ ] 193. Natural emergence of planets and moons from evolving disks, dust, collisions, accretion, gravity, and material interactions.
- [ ] 194. Protoplanetary disks, dust growth, pebble accretion, planetesimals, embryos, mergers, fragmentation, migration, resonances, and disk dispersal.
- [ ] 195. Rocky planets, iron-rich worlds, gas giants, ice giants, dwarf planets, moons, ocean worlds, ring systems, asteroids, comets, and unusual compositions.
- [ ] 196. Mass, radius, density, gravity, temperature, rotation, composition, core/mantle/crust, atmosphere, magnetic field, orbit, and formation history.
- [ ] 197. Planetary differentiation, volcanism, tectonics approximations, impacts, cratering, erosion, mountains, basins, oceans, ice, minerals, and surface evolution.
- [ ] 198. Atmosphere formation, capture, outgassing, escape, erosion, greenhouse effects, albedo, pressure, composition, clouds, winds, circulation, weather, and climate.
- [ ] 199. Tidal locking, tidal heating, Roche disruption, ring formation, moon capture, orbital decay, and long-term system stability.
- [ ] 200. Planet classification and habitability indicators derived from actual modeled properties.
- [ ] 201. Planet surfaces and atmospheres must be visually related to composition, temperature, geology, lighting, and environment.
- [ ] 202. No guarantee of life or habitability based solely on a planet's label.

### 17. Black holes and accretion systems
- [ ] 203. Black hole mass, spin, angular momentum, horizon scale, gravitational field, accretion, energy transfer, and compact-object state.
- [ ] 204. Schwarzschild/Kerr-inspired models and clearly identified relativistic approximations.
- [ ] 205. Matter and gas trajectories, capture, accretion, heating, collisions, angular momentum transport, and disk formation.
- [ ] 206. Accretion disks formed from evolved particles and fluid state, not fixed decorative rings.
- [ ] 207. Disk density, temperature, velocity, optical depth, emissivity, radiation, and spectrum.
- [ ] 208. Relativistic orbital effects, lensing, redshift, frame dragging, photon capture, shadows, tidal forces, and strong-gravity visuals.
- [ ] 209. Jets and outflows only when the modeled conditions support them; magnetic fields and accretion state influence behavior.
- [ ] 210. Black-hole mergers, spin evolution, gravitational-wave emission approximations, and remnant state.
- [ ] 211. Matter crossing the horizon must be tracked in the selected model with appropriate mass-energy and momentum accounting.
- [ ] 212. Black holes must affect surrounding systems through modeled gravity, radiation/accretion, and spacetime effects.

### 18. White holes, wormholes, and exotic states
- [ ] 213. White-hole models as explicitly hypothetical/speculative objects with defined state, interactions, and energy/momentum accounting.
- [ ] 214. Wormhole models as speculative spacetime or sandbox portal constructs with clear assumptions and conservation rules.
- [ ] 215. Exotic matter, antimatter, unusual phases, high-energy states, and theoretical model objects with documented constraints.
- [ ] 216. No unlimited energy, arbitrary negative mass, or untracked matter creation.
- [ ] 217. User-created exotic objects must be distinguishable from naturally emergent objects.
- [ ] 218. White-hole jets, wormhole entrances/exits, visual effects, and interactions must correspond to the selected experimental model.
- [ ] 219. Speculative objects must not be presented as established astrophysical facts.

### 19. Galaxies and cosmic structures
- [ ] 220. Galaxy formation and evolution from gravity, gas, stars, dark matter model components, and initial conditions.
- [ ] 221. Spiral, barred spiral, elliptical, irregular, dwarf, and other modeled galaxy structures.
- [ ] 222. Disk rotation, spheroids, bars, arms, density waves, stellar populations, gas distributions, and dark matter effects.
- [ ] 223. Galaxy mergers, tidal interactions, streams, starbursts, central black holes, feedback, outflows, and evolution.
- [ ] 224. Star clusters, globular clusters, open clusters, galactic halos, groups, clusters, filaments, voids, and large-scale structure.
- [ ] 225. Supermassive black hole growth, accretion, jets/outflows, gas heating/cooling, and star formation feedback.
- [ ] 226. Rotation curves, gravitational lensing, mass distributions, and observable diagnostics.
- [ ] 227. Structure formation must arise from the modeled initial conditions and dynamics rather than a fixed decorative galaxy template alone.

### 20. Life, abiogenesis, and biological evolution
- [ ] 228. Chemistry-to-life model with explicit abstractions, environmental prerequisites, and possibility of failure.
- [ ] 229. Chemical gradients, energy sources, catalytic networks, replication, mutation, heredity, compartments, selection, and complexity.
- [ ] 230. DNA/RNA/protein or other modeled genetic/chemical systems, cells, metabolism, reproduction, growth, adaptation, and population dynamics.
- [ ] 231. Organisms with traits, needs, energy budgets, life cycles, environmental tolerance, sensory capability, movement, interaction, and reproduction.
- [ ] 232. Evolution through mutation, selection, drift, recombination, ecological interaction, and environmental pressure where modeled.
- [ ] 233. Ecosystems, food webs, competition, cooperation, symbiosis, parasites, predators, prey, niches, extinction, and biodiversity.
- [ ] 234. Microbial life, multicellular organisms, plants, animals, and diverse speculative life forms within model constraints.
- [ ] 235. Life must be influenced by radiation, chemistry, atmosphere, climate, gravity, geology, resource availability, and environmental change.
- [ ] 236. Biological timescale acceleration without arbitrary guaranteed evolution.
- [ ] 237. Emergent traits and species histories, with inspectable ancestry and environmental context.
- [ ] 238. Habitability and life probability must be model outputs/indicators, not hardcoded certainty.

### 21. Cognition, consciousness-related behavior, and agents
- [ ] 239. Optional agent models with perception, sensory input, memory, attention, learning, prediction, planning, decision-making, goals, self-modeling, and behavior.
- [ ] 240. Agent cognition influenced by environment, body, energy, learning history, social interaction, and evolutionary constraints.
- [ ] 241. Behavioral complexity, communication, cooperation, competition, emotion-like control states, and social learning where modeled.
- [ ] 242. Multiple cognition architectures and complexity levels.
- [ ] 243. Agents can develop, learn, adapt, fail, die, or remain simple.
- [ ] 244. Consciousness-related features must be labeled as computational or behavioral proxies.
- [ ] 245. No unsupported claim that subjective consciousness is solved, measured, or proven by the simulator.
- [ ] 246. Inspectable decision histories, memory states, goals, relationships, and learning outcomes within available model scope.

### 22. Civilizations, culture, technology, and history
- [ ] 247. Civilization emergence from modeled life and agents where conditions permit.
- [ ] 248. Population growth, resource use, energy systems, agriculture, settlement, communication, cooperation, conflict, culture, institutions, knowledge, science, and engineering.
- [ ] 249. Technology development dependent on prerequisites, material availability, energy, knowledge, and social transmission.
- [ ] 250. Infrastructure, manufacturing, transport, environmental impact, trade, exploration, and technological change.
- [ ] 251. Spaceflight, planetary exploration, orbital infrastructure, advanced energy systems, stellar engineering, and other high technology as explicit model outcomes or sandbox capabilities.
- [ ] 252. Civilizations can rise, expand, fragment, stagnate, collapse, migrate, recover, or never appear.
- [ ] 253. Cultural, technological, demographic, ecological, and historical records.
- [ ] 254. Civilization-scale effects must feed back into planetary and environmental state.
- [ ] 255. No arbitrary civilization spawning without a clearly selected sandbox or scenario option.

### 23. Surface, atmosphere, and visual material realism
- [ ] 256. Physically informed rendering of stars, planets, moons, rings, asteroids, comets, black holes, disks, galaxies, gas clouds, plasma, nebulae, and other modeled objects.
- [ ] 257. Surface terrain, craters, mountains, valleys, tectonics, erosion, minerals, oceans, ice, deserts, vegetation, clouds, weather, and atmosphere where the simulation contains those states.
- [ ] 258. Surface colors, textures, roughness, reflectance, emissivity, scattering, metallic response, and thermal glow tied to composition and environmental state.
- [ ] 259. Multiple scales of detail from global appearance to close-up surfaces.
- [ ] 260. Terrain and surface patterns generated reproducibly from geological/material properties and physical history.
- [ ] 261. Accurate or clearly approximated illumination, shadows, atmospheric scattering, clouds, volumetric effects, reflection, refraction, and occlusion.
- [ ] 262. Star color and spectral appearance related to temperature/composition.
- [ ] 263. Accretion disk appearance related to matter, velocity, temperature, and radiation.
- [ ] 264. Black-hole lensing/shadow behavior related to the chosen gravity model.
- [ ] 265. Visual effects must not substitute for physical state or create unexplained physical forces.
- [ ] 266. Clear separation of real intensity and artistic exposure/tone mapping.
- [ ] 267. Consistent visual quality when zooming, moving the camera, selecting objects, and switching views.

### 24. Camera, scale, and exploration
- [ ] 268. Seamless practical navigation across cosmic, galactic, stellar, planetary, surface, microscopic, and particle scales.
- [ ] 269. Wide zoom range with stable camera behavior and understandable scale transitions.
- [ ] 270. Camera pan, orbit, rotate, zoom, follow, focus, target lock, and free exploration.
- [ ] 271. Smooth transitions between scale levels without sudden jumps, broken coordinates, flicker, or loss of object identity.
- [ ] 272. Correct relative positions and scale relationships within the selected visualization model.
- [ ] 273. Camera motion independent from physical simulation unless explicitly coupled.
- [ ] 274. Object picking and selection at all supported scales.
- [ ] 275. Visual scale bars, distance measurements, coordinate readouts, field-of-view information, and navigation aids.
- [ ] 276. Avoid motion sickness, camera snapping, jitter, precision loss, and confusing scale changes.
- [ ] 277. High-resolution object views and overview views must remain responsive.

### 25. User interaction and complete controls
- [ ] 278. FPS and performance telemetry.
- [ ] 279. Particle/object count and simulation scale controls.
- [ ] 280. Black-hole, white-hole, and wormhole creation/inspection tools.
- [ ] 281. Star aging and time multipliers.
- [ ] 282. Big Bang/cosmological initial condition controls.
- [ ] 283. Pause, resume, single-step, reset, restart, seeded regeneration, and save/load.
- [ ] 284. Object placement, drag interaction, velocity changes, impulses, mass/composition editing, and sandbox tools where appropriate.
- [ ] 285. Select, inspect, track, follow, compare, and bookmark objects.
- [ ] 286. Simulation speed, timestep, physical fidelity, visual quality, and performance controls.
- [ ] 287. Particle species, field layers, radiation spectrum, temperature, density, gravity, velocity, magnetic, and chemical overlays.
- [ ] 288. Scenario presets, custom initial conditions, and reproducible experiments.
- [ ] 289. Clear feedback for invalid inputs, unsupported settings, resource limits, and experimental features.
- [ ] 290. No inert, misleading, or decorative-only controls.
- [ ] 291. Controls must remain responsive during heavy simulation.

### 26. Scientific observability and diagnostics
- [ ] 292. Inspectable properties for every supported object, particle group, field, fluid region, star, planet, black hole, organism, agent, and civilization.
- [ ] 293. Mass, energy, momentum, angular momentum, charge, composition, temperature, density, pressure, velocity, orbit, spin, age, state, and relevant model-specific values.
- [ ] 294. Object history, ancestry, formation events, collision history, evolution, transformation, and causal relationships.
- [ ] 295. Physical field overlays, vector maps, potential maps, density maps, temperature maps, radiation spectra, trajectories, and interaction visualizations.
- [ ] 296. Global and local conservation metrics, numerical error, simulation stability, approximation level, and performance metrics.
- [ ] 297. Reproducible experiment logging, seed, scenario, model parameters, and time history.
- [ ] 298. Clear distinctions between measured simulation state, derived quantities, visual estimates, and speculative model outputs.
- [ ] 299. Diagnostics must not overwhelm the UI or cause performance problems.

### 27. Stability, correctness, and long-term operation
- [ ] 300. No uncontrolled numerical explosions, NaN propagation, infinities, invalid geometry, broken particle states, or corrupt object references.
- [ ] 301. Stable behavior under high density, extreme mass ratios, high velocities, high temperatures, strong fields, large particle counts, and long durations within supported model limits.
- [ ] 302. Reliable pause/resume, reset, time changes, fidelity changes, object creation, save/load, and scenario switching.
- [ ] 303. No gradual memory leaks, performance degradation, data corruption, or UI failure during long sessions.
- [ ] 304. Robust handling of object creation/destruction, merging, splitting, transformations, and event bursts.
- [ ] 305. Deterministic reproducibility where requested.
- [ ] 306. Accurate error reporting and recovery from invalid states.
- [ ] 307. Physics validation across known benchmark scenarios.
- [ ] 308. Honest reporting of numerical accuracy, model limits, and unverified behavior.

### 28. Complete Emscripten and browser reliability
- [ ] 309. Existing Emscripten toolchain and build structure remain supported.
- [ ] 310. Generated `index.html`, JavaScript glue, WASM, assets, and worker files load and operate correctly.
- [ ] 311. Correct browser input, rendering, event handling, memory management, and application lifecycle.
- [ ] 312. Smooth startup, loading, initialization, reset, and scenario transitions.
- [ ] 313. Responsive browser UI during simulation and large object creation.
- [ ] 314. Correct behavior through a supported local HTTP server and deployed hosting environment.
- [ ] 315. No avoidable WASM traps, missing assets, invalid imports, broken paths, or fatal browser console errors.
- [ ] 316. Clear resource-limit behavior and robust fallback where hardware or browser capabilities vary.
- [ ] 317. Current renderer and graphics API remain unchanged unless the existing project itself requires a small compatibility repair.
- [ ] 318. No OpenGL migration or replacement graphics engine.

### 29. Performance targets and quality guarantees
- [ ] 319. Maximum achievable real-time responsiveness on the target hardware.
- [ ] 320. Smooth rendering and simulation under representative, dense, and stress-test scenarios.
- [ ] 321. Minimal input-to-response latency.
- [ ] 322. Minimal frame-time variance and hitching.
- [ ] 323. Minimal memory overhead per simulated object and particle.
- [ ] 324. High throughput for gravity, collision, fields, fluid, radiation, chemistry, rendering, and UI.
- [ ] 325. Efficient scaling with increasing object count and simulation complexity.
- [ ] 326. Adaptive fidelity that prevents the UI from becoming unresponsive.
- [ ] 327. Stress tests for maximum supported object counts, complex scenes, long-duration evolution, and scale transitions.
- [ ] 328. Explicit benchmark data for FPS, frame time, steps/sec, memory, particle count, object count, and simulation error.
- [ ] 329. No claim of unlimited objects or literal zero lag on all hardware; require best possible optimized behavior and graceful, transparent quality scaling within defined limits.

### 30. Exhaustive model coverage and extensibility
- [ ] 330. Broad catalog of known physical processes and modeled interactions.
- [ ] 331. Data-driven species, materials, reaction networks, stellar classes, planetary types, biological traits, agent behaviors, and technology states.
- [ ] 332. Extensible model coverage without hardcoded restrictions to a few object classes.
- [ ] 333. Compatibility between model layers and consistent state transitions.
- [ ] 334. Clear handling of unknown, unmodeled, or speculative phenomena.
- [ ] 335. User-configurable parameters and experimental models.
- [ ] 336. Support for new scenarios, object types, field types, material types, and interactions without breaking existing systems.
- [ ] 337. Comprehensive documentation of actual feature coverage, fidelity, limitations, and validation.
- [ ] 338. The finished simulator must be a deeply integrated reality/universe sandbox—not merely a particle toy, orbital animation, visual effects demo, or static astronomical viewer.

### 31. Final quality expectation
- [ ] 339. The broadest possible physically grounded simulation scope.
- [ ] 340. The highest practical detail across matter, fields, radiation, celestial bodies, environments, life, cognition, and civilization.
- [ ] 341. Genuine emergence and interconnected cause-and-effect.
- [ ] 342. Scientifically informed behavior and honest approximations.
- [ ] 343. Extremely smooth interaction and no perceptible lag within supported workloads.
- [ ] 344. Maximum practical optimization across simulation, rendering, memory, loading, and UI.
- [ ] 345. Stable long-duration operation and reproducible results.
- [ ] 346. High visual realism and multiscale exploration.
- [ ] 347. Complete controls, inspection, diagnostics, and user experimentation.
- [ ] 348. Preservation of the existing engine, renderer, graphics API, and Emscripten workflow.
- [ ] 349. A working, compiled, tested, integrated application with no major requested feature intentionally left as a future phase.

## A3. Added from the latest message
- [~] Supernova as a sequence (core shrinks, light rises and fades, clumpy shell leaves over time)
- [~] Gradual change of size and colour between star phases
- [ ] Gradual creation and destruction for mergers, tidal disruption, planet formation
- [ ] Planet, star and black hole collisions that visibly deform and tear
- [ ] Pillars of Creation, many nebula types, all galaxy types
- [ ] Cosmic web look from the old version (reference file to be attached)
- [ ] Keep the current intro
- [ ] Better wormhole look and logic; black holes swallowing black holes
- [ ] "Add matter" button becomes a particle ejector that feels right
- [ ] Matter must not collect only around black holes
- [ ] Better universe boundary (not a visible rectangle)
- [ ] Real scales; Newtonian gravity and relativity
- [ ] Show things visually instead of in text; better UI; faster

# HANDOVER (newest state; overrides older marks above)

## Files and build
- `universe.c` is the whole app (C and inline JS). Output: `index.html`.
- `emcc universe.c -O3 -g1 -sSINGLE_FILE=1 -sINITIAL_MEMORY=134217728 -sEXPORTED_RUNTIME_METHODS=HEAPF32,HEAPU8,HEAPU32 -o index.html`
- With Debian emscripten 3.1.6 the command exits 1 in the HTML minifier after writing a working page.
- Native testing: stub `emscripten.h` and `page()`, include universe.c, call `reset()` and `frame(1)`, dump pixels.

## Owner wants
Realistic physics, real scales, gradual visible events (nothing popping), galaxies and structures like the early universe,
all kinds of cosmic objects, shown visually and not in text. `universe_web.c` has the cosmic web look they love.
Do not remove features without asking. Do not claim what was not tested.

## Done in this latest work (tested only as noted)
- Supernova sequence, larger for heavier stars (size scaling not visually tested)
- Disruption and merger over 70 steps (only black hole + star tested; the lens distorts the debris)
- Circular view, shrink-and-restart on Big Bang, clock-based seed, no birth swirl, continuous star colours
- Holes now wrap when panning (not tested by hand)

## Open, in suggested order
1. Stable orbits: track planets over many periods. A first fix (host gravity + softened speed) made proximity worse; reverted.
2. Structures and galaxies: compare with `universe_web.c` (LambdaCDM particle mesh, 256x256) and consider using it as the gravity core,
   with gas, stars and bodies on top. universe.c uses a 256x128 mesh, gas pressure and contact drag. Cause not yet proven.
3. Gas needs angular momentum and cooling to form disks and spirals.
4. Planet-planet, star-star tearing: test and improve visuals.
5. Real scales need zoom levels; current star radius to planet orbit is about 1:4 (real Sun to Mercury about 1:83).
6. Missing objects: moons, asteroids, comets, rings, nebula types, pillars, galaxy types, quasars.
7. Wormhole look and logic, relativity, UI, performance (frame rate never measured).

## Knowledge log (append after every change)
- Tear debris was 24 discs per body and looked like bead chains; now a core plus 700 faint points (`bodies_draw`).
- Holes started at fixed positions, partly outside the circle. They now spawn at the view centre, are bigger and drift with gas gravity.
- Gas colour is a false-colour nebula palette (density, metals, spatial patches). It is artistic, not spectral physics.
- Tear test: force a HOLE and a STAR 10 units apart natively, render at steps 2, 20, 40, 68.
- Feedback: owner tests by eye and sends screenshots. Check the pictures before claiming an improvement.

# HANDOVER 2026-12-26 (newest; overrides everything above)

## Next agent: files
`universe.c` (source), `index.html` (build), this file. `universe_web.c` was never supplied; ask the owner.
Build (full optimisation): `emcc universe.c -O3 -g1 -sSINGLE_FILE=1 -sINITIAL_MEMORY=134217728 -sEXPORTED_RUNTIME_METHODS=HEAPF32,HEAPU8,HEAPU32 -o index.html`
This build was linked at -O1 (conda binaryen mismatch), so it may be slower than the previous one. Rebuild with a matched emsdk.

## Done now
- Gravity: longer range (-0.35/(k2+0.006)), fading after step 260 as a stand-in for expansion (not Friedmann dynamics).
- Planets on Kepler rails around their star (approximation: no planet-planet gravity until released).
- Heavier protostars possible; holes accrete slower; Hawking evaporation, hugely time-compressed (real stellar holes are far too cold to see it).
- Tidal debris along the line between bodies; hard impacts break both.
- Smaller user holes, soft-glow white hole (hypothetical object), gas hue regions (artistic), collapse to a point, quieter UI with hide button.

## Tested
Headless, seed 7: gas parcels 289k-294k of 300k at steps 900 and 2000; web and stars visible at 2000.
NOT tested: browser, phone, restart animation, white hole, planets over many orbits, collisions, evaporation, very massive stars, frame rate.

## TODO, in order
1. Owner checks the untested items by eye.
2. Performance: matched toolchain, profile fluid/gravity, then SIMD.
3. Galaxies: disks with angular momentum and cooling; spiral/elliptical presets; central holes.
4. Moons, asteroids, comets, rings, quasars, nebula types, pillars.
5. Scale: zoom levels with their own coordinates (Sun radius : 1 AU is about 1:215; one flat grid cannot hold that).
6. Surfaces and lighting for planets; wormhole look; relativity beyond lensing.
7. Research published methods (particle-mesh, SPH, Barnes-Hut); check licences before reusing code.

## 2026-12-26, collisions and tails
- Swept contact test. Faster than escape speed: rebound (restitution 0.5) plus a little debris; slower: stick and merge.
- Tidal tail is narrow and drawn only toward black holes.
- Tested natively, two equal stars head-on, 100 steps, closing speeds 0.05, 0.5, 2, 6: no pass-through.
- NOT tested: unequal or grazing hits, three-body pileups, planets, the tail's look by eye. Gas still passes over bodies.
- Open: square-edged purple gas patches in owner screenshots (likely the gravity/fluid mesh; unconfirmed).

## 2026-12-26, objects and interaction
- Gas now feels stars and holes (they were missing from the gravity mesh). GB x3, later-time gravity floor 0.16.
- Sparks on every contact. Step 320 places: 5 template galaxies, 2 star clusters, 2 magnetars, pulsar, white dwarf, massive stars, brown dwarfs, 3 small primordial holes.
- Galaxy shapes are drawn templates round a moving hole, NOT simulated. Jets, disks, magnetar loops and Hawking glow are illustrations.
- Tested: one headless picture at step 700 only. Not tested: sparks, evaporation, galaxy merger, bubbles, long runs.
- TODO: real particle galaxies and disks; comets, moons, rings, asteroids.

## 2026-12-26, squares, stability, galaxy growth
- Square clumps: cloud-in-cell gravity, dithered gas cells.
- Removed all spawned objects and drawn galaxy templates. Up to 6 galaxy centres appear from step 300 at the densest gas; disks grow from captured gas (spin and cooling are imposed rules, not emergent).
- Calmer: GB 0.006, drag on bodies. Magnetars now come from supernovae.
- Lost with the removal: ring/barred presets, guaranteed rare objects, star clusters, brown dwarfs, primordial holes.
- Tested: headless still at step 1500. Stability over motion, phone, browser not tested. No real spiral arms yet.

## 2026-12-26, orbits and less destruction
- `settle()` eases each body into a circular orbit round its strongest heavier neighbour. This is an imposed rule, not pure N-body gravity.
- Planets and grown stars deflect on contact; protostar clumps, neutron star pairs and black holes can still destroy.
- Black holes are always drawn (galaxy centres were nearly invisible). Jets removed.
- Measured natively, 1500 steps, seeds 7/11/23: bodies torn 699/607/619 before, 151/285/304 after; alive 84/60/40 before, 498/391/414 after.
- Most remaining losses are planets and stars eaten by black holes. Body cap (500) is nearly reached. Orbits in motion not checked by eye.

## 2026-12-26, motion and interaction
- Less damping and more late gravity so the web keeps moving. Galaxy centres attract each other; disk stars feel all of them (tides, hand-over after mergers).
- Bodies and user holes are turned back at radius 232, so they stay inside the drawn circle (an artificial wall).
- Measured natively, seed 7: galaxy centres move between steps 500/1000/1500; bodies outside the circle 3/1/0 (wall applies to centre radius).
- Disk star count fell from 5453 to 2534 between steps 1000 and 1500 (mergers strip disks); watch this.
